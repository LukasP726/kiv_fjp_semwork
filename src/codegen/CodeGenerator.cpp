#include "CodeGenerator.h"
#include <stdexcept>
#include <string>

namespace codegen {

void CodeGenerator::generate(JazykParser::ProgramContext* program) {
    instructions_.clear();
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
    scopes_.clear();
    enterScope();

    nextAddress_ = 3;

    emit(OpCode::INT, 0, 0);

    for (auto* statement : ctx->statement()) {
        visit(statement);
    }

    instructions_[0].argument = nextAddress_;

    emit(OpCode::RET, 0, 0);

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
        const SymbolAddress* address = findAddress(name);

        if (!address) {
            throw std::runtime_error(
                "Interni chyba codegenu: neznamy symbol " + name
            );
        }

        emit(OpCode::LOD, address->level, address->address);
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

    const int address = nextAddress_++;

    scopes_.back()[name] = {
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
    const SymbolAddress* address = findAddress(name);

    if (!address) {
        throw std::runtime_error(
            "Interni chyba codegenu: neznamy symbol " + name
        );
    }

    visit(ctx->expression());

    emit(OpCode::STO, address->level, address->address);

    return {};
}

void CodeGenerator::enterScope() {
    scopes_.emplace_back();
}

void CodeGenerator::leaveScope() {
    if (scopes_.size() > 1) {
        scopes_.pop_back();
    }
}

const SymbolAddress* CodeGenerator::findAddress(
    const std::string& name
) const {
    for (auto it = scopes_.rbegin(); it != scopes_.rend(); ++it) {
        const auto symbol = it->find(name);

        if (symbol != it->end()) {
            return &symbol->second;
        }
    }

    return nullptr;
}


std::any CodeGenerator::visitIfStatement(
    JazykParser::IfStatementContext* ctx
) {
    visit(ctx->expression());

    // Skok na větev ELSE, pokud podmínka není splněna.
    const std::size_t elseJump = instructions_.size();
    emit(OpCode::JMC, 0, 0);

    enterScope();

    for (auto* statement : ctx->statementList(0)->statement()) {
        visit(statement);
    }

    leaveScope();

    if (ctx->statementList().size() > 1) {
        const std::size_t endJump = instructions_.size();
        emit(OpCode::JMP, 0, 0);

        instructions_[elseJump].argument =
            static_cast<int>(instructions_.size());

        enterScope();

        for (auto* statement : ctx->statementList(1)->statement()) {
            visit(statement);
        }

        leaveScope();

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

    enterScope();

    for (auto* statement : ctx->statementList()->statement()) {
        visit(statement);
    }

    leaveScope();

    emit(
        OpCode::JMP,
        0,
        static_cast<int>(loopStart)
    );

    instructions_[exitJump].argument =
        static_cast<int>(instructions_.size());

    return {};
}

} // namespace codegen