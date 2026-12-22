#include "CodeGenerator.h"
#include <stdexcept>
#include <string>
#include <limits>
#include <variant>

namespace codegen {

CodeGenerator::CodeGenerator(
    const semantic::SemanticAnalyzer& semanticAnalyzer
)
    : semanticAnalyzer_(semanticAnalyzer) {
}   

void CodeGenerator::generate(JazykParser::ProgramContext* program) {
    instructions_.clear();
    addresses_.clear();
    nextAddress_ = 3;

    visit(program);
}

const std::vector<Instruction>& CodeGenerator::instructions() const {
    return instructions_;
}

void CodeGenerator::emit(OpCode opcode, int level, int argument) {
    instructions_.push_back({opcode, level, argument});
}

std::any CodeGenerator::visitProgram(
    JazykParser::ProgramContext* ctx
) {
    instructions_.clear();
    addresses_.clear();
    procedures_.clear();
    procedureScopes_.clear();
    pendingCalls_.clear();

    currentFrameAddress_ = 3;
    currentProcedureScope_ = 0;

    // Rezervace instrukce INT hlavního programu.
    emit(OpCode::INT, 0, 0);

    // Generování hlavního programu.
    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    // Nastavení velikosti hlavního rámce.
    instructions_[0].argument = currentFrameAddress_;

    // Ukončení hlavního programu.
    emit(OpCode::RET, 0, 0);

    // Generování procedur.
    for (auto* procedure : ctx->procedureDeclaration()) {
        visit(procedure);
    }

    for (const auto& [instructionIndex, name] : pendingCalls_) {
        const auto it = procedures_.find(name);
    
        if (it == procedures_.end()) {
            throw std::runtime_error(
                "Interni chyba codegenu: nenalezena procedura " + name
            );
        }
    
        instructions_[instructionIndex].argument =
            it->second.address;
    }

    return {};
}

std::any CodeGenerator::visitAdditive(
    JazykParser::AdditiveContext* ctx
) {
    visit(ctx->multiplicative(0));

    for (std::size_t i = 1; i < ctx->multiplicative().size(); ++i) {
        visit(ctx->multiplicative(i));

        const std::string op = ctx->children[2 * i - 1]->getText();

        if (op == "plus") {
            emit(OpCode::OPR, 0, 2);
        } else {
            emit(OpCode::OPR, 0, 3);
        }
    }

    return {};
}

std::any CodeGenerator::visitMultiplicative(
    JazykParser::MultiplicativeContext* ctx
) {
    visit(ctx->unary(0));

    for (std::size_t i = 1; i < ctx->unary().size(); ++i) {
        visit(ctx->unary(i));

        const std::string op = ctx->children[2 * i - 1]->getText();

        if (op == "krát") {
            emit(OpCode::OPR, 0, 4);
        } else {
            emit(OpCode::OPR, 0, 5);
        }
    }

    return {};
}

std::any CodeGenerator::visitUnary(
    JazykParser::UnaryContext* ctx
) {
    if (ctx->primary()) {
        visit(ctx->primary());
        return {};
    }

    visit(ctx->unary());

    if (ctx->MINUS()) {
        emit(OpCode::OPR, 0, 1);
    } else if (ctx->NE()) {
        emit(OpCode::LIT, 0, 0);
        emit(OpCode::OPR, 0, 8);
    }

    return {};
}

std::any CodeGenerator::visitPrimary(
    JazykParser::PrimaryContext* ctx
) {
    if (ctx->INTEGER()) {
        const long long value = std::stoll(ctx->INTEGER()->getText());
        emit(OpCode::LIT, 0, static_cast<int>(value));
    } else if (ctx->IDENTIFIER()) {
        const std::string name = ctx->IDENTIFIER()->getText();

        const semantic::Symbol* symbol =
            semanticAnalyzer_.symbolTable().lookupFromScope(
                name,
                scopeIdFor(ctx)
            );

        if (!symbol) {
            throw std::runtime_error(
                "Interni chyba codegenu: neznamy symbol " + name
            );
        }

        if (symbol->kind == semantic::SymbolKind::Constant) {
            if (!symbol->constantValue) {
                throw std::runtime_error(
                    "Interni chyba codegenu: konstanta nema hodnotu " + name
                );
            }

            if (const auto* integer =
                    std::get_if<long long>(&*symbol->constantValue)) {
                if (*integer < std::numeric_limits<int>::min() ||
                    *integer > std::numeric_limits<int>::max()) {
                    throw std::runtime_error(
                        "Konstanta je mimo rozsah PL/0: " + name
                    );
                }

                emit(OpCode::LIT, 0, static_cast<int>(*integer));
            } else if (const auto* boolean =
                           std::get_if<bool>(&*symbol->constantValue)) {
                emit(OpCode::LIT, 0, *boolean ? 1 : 0);
            }
        } else if (symbol->kind == semantic::SymbolKind::Variable) {
            const SymbolAddress* address = findAddress(
                name,
                scopeIdFor(ctx)
            );

            if (!address) {
                throw std::runtime_error(
                    "Interni chyba codegenu: nenalezena adresa promenne " + name
                );
            }
            const std::size_t symbolFrame =
            semanticAnalyzer_.symbolTable().frameOwnerScopeId(symbol->scopeId);
        
        const std::size_t currentFrame =
            currentProcedureScope_ == 0
                ? 0
                : currentProcedureScope_;
        
        const int level = symbolFrame == currentFrame ? 0 : 1;
        
            emit(OpCode::LOD, level, address->address);
        } else {
            throw std::runtime_error(
                "Interni chyba codegenu: neocekavany typ symbolu " + name
            );
        }
    } else if (ctx->PRAVDA()) {
        emit(OpCode::LIT, 0, 1);
    } else if (ctx->NEPRAVDA()) {
        emit(OpCode::LIT, 0, 0);
    } else if (ctx->expression()) {
        visit(ctx->expression());
    }

    return {};
}

std::any CodeGenerator::visitLogicalOr(
    JazykParser::LogicalOrContext* ctx
) {
    visit(ctx->logicalAnd(0));

    for (std::size_t i = 1; i < ctx->logicalAnd().size(); ++i) {
        const std::size_t falseJump = instructions_.size();
        emit(OpCode::JMC, 0, 0);

        // Levý operand je true, výsledek OR je true.
        emit(OpCode::LIT, 0, 1);

        const std::size_t endJump = instructions_.size();
        emit(OpCode::JMP, 0, 0);

        // Levý operand byl false, vyhodnotíme pravý.
        instructions_[falseJump].argument =
            static_cast<int>(instructions_.size());

        visit(ctx->logicalAnd(i));

        instructions_[endJump].argument =
            static_cast<int>(instructions_.size());
    }

    return {};
}

std::any CodeGenerator::visitLogicalAnd(
    JazykParser::LogicalAndContext* ctx
) {
    visit(ctx->comparison(0));

    for (std::size_t i = 1; i < ctx->comparison().size(); ++i) {
        const std::size_t falseJump = instructions_.size();
        emit(OpCode::JMC, 0, 0);

        // Levý operand je true, vyhodnotíme pravý.
        visit(ctx->comparison(i));

        const std::size_t endJump = instructions_.size();
        emit(OpCode::JMP, 0, 0);

        // Levý operand byl false, výsledek AND je false.
        instructions_[falseJump].argument =
            static_cast<int>(instructions_.size());

        emit(OpCode::LIT, 0, 0);

        instructions_[endJump].argument =
            static_cast<int>(instructions_.size());
    }

    return {};
}

std::any CodeGenerator::visitComparison(
    JazykParser::ComparisonContext* ctx
) {
    visit(ctx->additive(0));

    if (ctx->additive().size() < 2) {
        return {};
    }

    visit(ctx->additive(1));

    if (ctx->JE_ROVNO()) {
        emit(OpCode::OPR, 0, 8);
    } else if (ctx->NENI_ROVNO()) {
        emit(OpCode::OPR, 0, 9);
    } else if (ctx->JE_MENSI_NEZ()) {
        emit(OpCode::OPR, 0, 10);
    } else if (ctx->JE_VETSI_NEBO_ROVNO()) {
        emit(OpCode::OPR, 0, 11);
    } else if (ctx->JE_VETSI_NEZ()) {
        emit(OpCode::OPR, 0, 12);
    } else if (ctx->JE_MENSI_NEBO_ROVNO()) {
        emit(OpCode::OPR, 0, 13);
    }

    return {};
}

std::any CodeGenerator::visitVariableDeclaration(
    JazykParser::VariableDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();
    const std::size_t scopeId = scopeIdFor(ctx);

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeId
        );

    if (symbol == nullptr ||
        symbol->kind != semantic::SymbolKind::Variable) {
        throw std::runtime_error(
            "Interni chyba codegenu: nenalezena promenna " + name
        );
    }

    const int address = currentFrameAddress_++;

    addresses_[symbol->scopeId][name] = {
        0,
        address
    };

    // Inicializace proměnné.
    visit(ctx->expression());

    emit(OpCode::STO, 0, address);

    return {};
}

std::any CodeGenerator::visitAssignment(
    JazykParser::AssignmentContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeIdFor(ctx)
        );

    if (!symbol) {
        throw std::runtime_error(
            "Interni chyba codegenu: neznamy symbol " + name
        );
    }

    const SymbolAddress* address = findAddress(
        name,
        scopeIdFor(ctx)
    );

    if (!address) {
        throw std::runtime_error(
            "Interni chyba codegenu: nenalezena adresa promenne " + name
        );
    }

    visit(ctx->expression());

    const std::size_t symbolFrame =
    semanticAnalyzer_.symbolTable().frameOwnerScopeId(symbol->scopeId);

    const std::size_t currentFrame =
    currentProcedureScope_ == 0
        ? 0
        : currentProcedureScope_;

    const int level = symbolFrame == currentFrame ? 0 : 1;

    emit(OpCode::STO, level, address->address);

    return {};
}


const SymbolAddress* CodeGenerator::findAddress(
    const std::string& name,
    std::size_t scopeId
) const {
    const semantic::Symbol* symbol =
        semanticAnalyzer_.symbolTable().lookupFromScope(
            name,
            scopeId
        );

    if (symbol == nullptr) {
        return nullptr;
    }

    const auto scopeIt = addresses_.find(symbol->scopeId);

    if (scopeIt == addresses_.end()) {
        return nullptr;
    }

    const auto addressIt = scopeIt->second.find(name);

    if (addressIt == scopeIt->second.end()) {
        return nullptr;
    }

    return &addressIt->second;
}


std::any CodeGenerator::visitIfStatement(
    JazykParser::IfStatementContext* ctx
) {
    visit(ctx->expression());

    // Skok na větev ELSE, pokud podmínka není splněna.
    const std::size_t elseJump = instructions_.size();
    emit(OpCode::JMC, 0, 0);


    for (auto* statement : ctx->statementList(0)->statement()) {
        visit(statement);
    }


    if (ctx->statementList().size() > 1) {
        const std::size_t endJump = instructions_.size();
        emit(OpCode::JMP, 0, 0);

        instructions_[elseJump].argument =
            static_cast<int>(instructions_.size());


        for (auto* statement : ctx->statementList(1)->statement()) {
            visit(statement);
        }

        instructions_[endJump].argument =
            static_cast<int>(instructions_.size());
    } else {
        instructions_[elseJump].argument =
            static_cast<int>(instructions_.size());
    }

    return {};
}

std::any CodeGenerator::visitWhileStatement(
    JazykParser::WhileStatementContext* ctx
) {
    const std::size_t loopStart = instructions_.size();

    visit(ctx->expression());

    const std::size_t exitJump = instructions_.size();
    emit(OpCode::JMC, 0, 0);


    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    emit(
        OpCode::JMP,
        0,
        static_cast<int>(loopStart)
    );

    instructions_[exitJump].argument =
        static_cast<int>(instructions_.size());

    return {};
}

std::size_t CodeGenerator::scopeIdFor(
    antlr4::ParserRuleContext* ctx
) const {
    return semanticAnalyzer_.scopeId(ctx);
}

std::any CodeGenerator::visitConstantDeclaration(
    JazykParser::ConstantDeclarationContext* ctx
) {
    // Konstanty jsou vyhodnoceny během sémantické analýzy.
    // V PL/0 proto nepotřebují vlastní paměťovou adresu
    // ani generování instrukcí.
    return {};
}

std::any CodeGenerator::visitProcedureDeclaration(
    JazykParser::ProcedureDeclarationContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();
    const std::size_t scopeId = scopeIdFor(ctx);

    // Začátek procedury v instrukčním programu.
    const int procedureAddress =
        static_cast<int>(instructions_.size());

    procedures_[name] = {
        procedureAddress,
        0
    };

    procedureScopes_[name] = scopeId;

    // Uložení kontextu aktuálního rámce.
    const int previousFrameAddress = currentFrameAddress_;
    const std::size_t previousProcedureScope =
        currentProcedureScope_;

    // Začínáme nový rámec procedury.
    currentFrameAddress_ = 3;
    currentProcedureScope_ = scopeId;

    // Rezervace instrukce INT.
    const std::size_t intInstruction = instructions_.size();
    emit(OpCode::INT, 0, 0);

    // Generování těla procedury.
    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    // Nastavení velikosti rámce.
    instructions_[intInstruction].argument =
        currentFrameAddress_;

    // Návrat z procedury.
    emit(OpCode::RET, 0, 0);

    // Obnovení předchozího rámce.
    currentFrameAddress_ = previousFrameAddress;
    currentProcedureScope_ = previousProcedureScope;

    return {};
}

std::any CodeGenerator::visitProcedureCall(
    JazykParser::ProcedureCallContext* ctx
) {
    const std::string name = ctx->IDENTIFIER()->getText();

    // Hlavní program volá proceduru na úrovni 0.
    // Procedura volá jinou proceduru přes statický odkaz
    // na globální rozsah, tedy na úrovni 1.
    const int level = currentProcedureScope_ == 0 ? 0 : 1;

    const std::size_t instructionIndex = instructions_.size();

    emit(OpCode::CAL, level, 0);

    pendingCalls_.push_back({
        instructionIndex,
        name
    });

    return {};
}

std::any CodeGenerator::visitWriteStatement(
    JazykParser::WriteStatementContext* ctx
) {
    visit(ctx->expression());

    emit(OpCode::WRI, 0, 0);

    return {};
}

int CodeGenerator::allocateFrameSlot() {
    return currentFrameAddress_++;
}

} // namespace codegen