#include "PL0Backend.h"

#include <stdexcept>
#include <type_traits>
#include <utility>
#include <unordered_map>
#include <vector>

namespace backend {

void PL0Backend::emit(
    OpCode opcode,
    int level,
    int argument
) {
    instructions_.push_back({opcode, level, argument});
}

int PL0Backend::allocateFrameSlot() {
    return currentFrameAddress_++;
}

int PL0Backend::registerAddress(
    ir::VirtualRegister reg
) const {
    const auto it = registerAddresses_.find(reg);

    if (it == registerAddresses_.end()) {
        throw std::runtime_error(
            "PL0 backend: neznamy virtualni registr"
        );
    }

    return it->second;
}

int PL0Backend::variableAddress(
    const ir::SymbolRef& symbol
) const {
    const auto scopeIt =
        variableAddresses_.find(symbol.scopeId);

    if (scopeIt == variableAddresses_.end()) {
        throw std::runtime_error(
            "PL0 backend: neznamy scope promenne " + symbol.name
        );
    }

    const auto addressIt =
        scopeIt->second.find(symbol.name);

    if (addressIt == scopeIt->second.end()) {
        throw std::runtime_error(
            "PL0 backend: nenalezena promenna " + symbol.name
        );
    }

    return addressIt->second.address;
}

int PL0Backend::variableLevel(
    const ir::SymbolRef& symbol
) const {
    // Hlavni program pouziva svuj vlastni ramec.
    if (currentScopeId_ == 0) {
        return 0;
    }

    // Procedura pristupuje ke globalnim promennym
    // pres statickou vazbu na ramec hlavniho programu.
    if (symbol.scopeId == 0) {
        return 1;
    }

    // Lokalni promenne procedury.
    return 0;
}

void PL0Backend::prepareProcedure(
    const ir::IRProcedure& procedure
) {
    labelAddresses_.clear();
    currentScopeId_ = procedure.scopeId;
    currentFrameAddress_ = 3;

    // Parametry lezi pred hlavickou aktualniho ramce.
    const int parameterCount =
    static_cast<int>(procedure.parameters.size());

    for (int i = 0; i < parameterCount; ++i) {
    const auto& parameter = procedure.parameters[i];

    auto& scopeAddresses =
        variableAddresses_[parameter.scopeId];

    if (scopeAddresses.find(parameter.name) !=
        scopeAddresses.end()) {
        throw std::runtime_error(
            "PL0 backend: duplicitni alokace parametru "
            + parameter.name
        );
    }

    scopeAddresses.emplace(
        parameter.name,
        PL0SymbolAddress{
            0,
            -parameterCount + i
        }
    );
    }

    registerAddresses_.clear();

    // Kazdy virtualni registr dostane vlastni slot.
    for (ir::VirtualRegister reg = 0;
         reg < procedure.nextRegister;
         ++reg) {
        registerAddresses_[reg] = allocateFrameSlot();
    }

    // Promenne se alokuji pred generovanim instrukci,
    // aby jejich adresy byly dostupne i pri drivejsim pouziti.
    for (const auto& instruction : procedure.instructions) {
        const auto* declaration =
            std::get_if<ir::DeclareVariable>(&instruction);

        if (declaration == nullptr) {
            continue;
        }

        const auto& symbol = declaration->symbol;

        auto& scopeAddresses =
            variableAddresses_[symbol.scopeId];

        if (scopeAddresses.find(symbol.name) !=
            scopeAddresses.end()) {
            throw std::runtime_error(
                "PL0 backend: duplicitni alokace promenne "
                + symbol.name
            );
        }

        scopeAddresses.emplace(
            symbol.name,
            PL0SymbolAddress{
                0,
                allocateFrameSlot()
            }
        );
    }
}

void PL0Backend::generateProcedure(
    const ir::IRProcedure& procedure
) {
    using PhiCopy = std::pair<
        ir::VirtualRegister,
        ir::VirtualRegister
    >;

    std::unordered_map<ir::Label, std::vector<PhiCopy>> phiCopies;

    for (const auto& instruction : procedure.instructions) {
        const auto* phi = std::get_if<ir::Phi>(&instruction);

        if (phi == nullptr) {
            continue;
        }

        for (const auto& incoming : phi->incoming) {
            phiCopies[incoming.predecessor].emplace_back(
                incoming.value,
                phi->result
            );
        }
    }

    bool hasCurrentBlockLabel = false;
    ir::Label currentBlockLabel = 0;

    for (const auto& instruction : procedure.instructions) {
        if (const auto* constant =
                std::get_if<ir::LoadConstant>(&instruction)) {

            int value = 0;

            if (const auto* integer =
                    std::get_if<long long>(&constant->value)) {
                value = static_cast<int>(*integer);
            } else {
                value = std::get<bool>(constant->value) ? 1 : 0;
            }

            emit(OpCode::LIT, 0, value);
            emit(
                OpCode::STO,
                0,
                registerAddress(constant->result)
            );

        } else if (const auto* load =
                       std::get_if<ir::LoadVariable>(&instruction)) {

            emit(
                OpCode::LOD,
                variableLevel(load->symbol),
                variableAddress(load->symbol)
            );

            emit(
                OpCode::STO,
                0,
                registerAddress(load->result)
            );

        } else if (const auto* store =
                       std::get_if<ir::StoreVariable>(&instruction)) {

            emit(
                OpCode::LOD,
                0,
                registerAddress(store->value)
            );

            emit(
                OpCode::STO,
                variableLevel(store->symbol),
                variableAddress(store->symbol)
            );

        } else if (const auto* copy =
                       std::get_if<ir::CopyValue>(&instruction)) {

            emit(
                OpCode::LOD,
                0,
                registerAddress(copy->source)
            );

            emit(
                OpCode::STO,
                0,
                registerAddress(copy->destination)
            );

        } else if (const auto* binary =
                       std::get_if<ir::BinaryOperation>(&instruction)) {

            emit(
                OpCode::LOD,
                0,
                registerAddress(binary->left)
            );

            emit(
                OpCode::LOD,
                0,
                registerAddress(binary->right)
            );

            int operation = 0;

            switch (binary->op) {
                case ir::BinaryOperator::Add:
                    operation = 2;
                    break;

                case ir::BinaryOperator::Subtract:
                    operation = 3;
                    break;

                case ir::BinaryOperator::Multiply:
                    operation = 4;
                    break;

                case ir::BinaryOperator::Divide:
                    operation = 5;
                    break;

                case ir::BinaryOperator::Equal:
                    operation = 8;
                    break;

                case ir::BinaryOperator::NotEqual:
                    operation = 9;
                    break;

                case ir::BinaryOperator::LessThan:
                    operation = 10;
                    break;

                case ir::BinaryOperator::GreaterEqual:
                    operation = 11;
                    break;

                case ir::BinaryOperator::GreaterThan:
                    operation = 12;
                    break;

                case ir::BinaryOperator::LessEqual:
                    operation = 13;
                    break;

                default:
                    throw std::runtime_error(
                        "PL0 backend: neznamy binarni operator"
                    );
            }

            emit(OpCode::OPR, 0, operation);

            emit(
                OpCode::STO,
                0,
                registerAddress(binary->result)
            );

        } else if (const auto* unary =
                       std::get_if<ir::UnaryOperation>(&instruction)) {

            emit(
                OpCode::LOD,
                0,
                registerAddress(unary->operand)
            );

            switch (unary->op) {
                case ir::UnaryOperator::Negate:
                    emit(OpCode::OPR, 0, 1);
                    break;

                case ir::UnaryOperator::LogicalNot:
                    emit(OpCode::LIT, 0, 0);
                    emit(OpCode::OPR, 0, 8);
                    break;

                default:
                    throw std::runtime_error(
                        "PL0 backend: neznamy unarni operator"
                    );
            }

            emit(
                OpCode::STO,
                0,
                registerAddress(unary->result)
            );

        } else if (std::holds_alternative<ir::DeclareVariable>(
                instruction)) {

            continue;

        } else if (const auto* jump =
            std::get_if<ir::Jump>(&instruction)) {

            if (hasCurrentBlockLabel) {
            const auto copies = phiCopies.find(
            currentBlockLabel
            );

            if (copies != phiCopies.end()) {
            for (const auto& copy : copies->second) {
                emit(
                    OpCode::LOD,
                    0,
                    registerAddress(copy.first)
                );

                emit(
                    OpCode::STO,
                    0,
                    registerAddress(copy.second)
                );
        }
    }
    }

    const std::size_t index = instructions_.size();

    emit(OpCode::JMP, 0, 0);

    pendingJumps_.push_back({
    index,
    jump->target
    });

    hasCurrentBlockLabel = false;

    } else if (const auto* conditionalJump =
                std::get_if<ir::JumpIfFalse>(&instruction)) {

        emit(
            OpCode::LOD,
            0,
            registerAddress(conditionalJump->condition)
        );

        const std::size_t index = instructions_.size();

        emit(OpCode::JMC, 0, 0);

        pendingJumps_.push_back({
            index,
            conditionalJump->target
        });

    } else if (const auto* label =
                std::get_if<ir::LabelDefinition>(&instruction)) {

        const auto result = labelAddresses_.emplace(
            label->label,
            static_cast<int>(instructions_.size())
        );

        if (!result.second) {
            throw std::runtime_error(
                "PL0 backend: duplicitni definice labelu"
            );
        }

        currentBlockLabel = label->label;
        hasCurrentBlockLabel = true;

    } else if (std::holds_alternative<ir::Phi>(instruction)) {

        continue;

    } else if (const auto* read =
                   std::get_if<ir::ReadCharacter>(&instruction)) {

        emit(OpCode::REA, 0, 0);

        emit(
            OpCode::STO,
            0,
            registerAddress(read->result)
        );

    } else if (const auto* write =
                   std::get_if<ir::WriteCharacter>(&instruction)) {

        emit(
            OpCode::LOD,
            0,
            registerAddress(write->value)
        );

        emit(OpCode::WRI, 0, 0);

    } else if (const auto* call =
        std::get_if<ir::Call>(&instruction)) {

            const int level = currentScopeId_ == 0 ? 0 : 1;

            const bool hasResult = call->result.has_value();
        
            // Rezervujeme slot pro navratovou hodnotu.
            if (hasResult) {
                emit(OpCode::LIT, 0, 0);
            }
        
            // Argumenty ukladame na zasobnik v poradi deklarace.
            for (const auto argument : call->arguments) {
                emit(
                    OpCode::LOD,
                    0,
                    registerAddress(argument)
                );
            }
        
            const std::size_t index = instructions_.size();
        
            emit(OpCode::CAL, level, 0);
        
            pendingCalls_.push_back({
                index,
                call->procedure,
                level
            });
        
            // Po navratu je obnovena B volajiciho.
            // Navratovy slot lezi za jeho alokovanym ramcem.
            if (hasResult) {
                emit(
                    OpCode::LOD,
                    0,
                    currentFrameAddress_
                );

                emit(
                    OpCode::STO,
                    0,
                    registerAddress(*call->result)
                );
            }
        
            // Uvolnime argumenty a pripadny navratovy slot.
            const int cleanupCount =
                static_cast<int>(call->arguments.size()) +
                (hasResult ? 1 : 0);
        
            if (cleanupCount > 0) {
                emit(OpCode::INT, 0, -cleanupCount);
            }

    } else if (const auto* returnInstruction =
        std::get_if<ir::Return>(&instruction)) {

        if (returnInstruction->value.has_value()) {
            emit(
                OpCode::LOD,
                0,
                registerAddress(*returnInstruction->value)
            );

            const int returnSlotOffset =
                -static_cast<int>(procedure.parameters.size()) - 1;

            emit(
                OpCode::STO,
                0,
                returnSlotOffset
            );
        }

        emit(OpCode::RET, 0, 0);

    } else {
        throw std::runtime_error(
            "PL0 backend: instrukce zatim neni podporovana"
        );
    }
    }
}

void PL0Backend::patchJumps() {
    for (const auto& jump : pendingJumps_) {
        const auto target = labelAddresses_.find(jump.target);

        if (target == labelAddresses_.end()) {
            throw std::runtime_error(
                "PL0 backend: nedefinovany cilovy label"
            );
        }

        instructions_.at(jump.instructionIndex).argument =
            target->second;
    }

    pendingJumps_.clear();
}

void PL0Backend::patchCalls() {
    for (const auto& call : pendingCalls_) {
        const auto target =
            procedureAddresses_.find(call.procedure);

        if (target == procedureAddresses_.end()) {
            throw std::runtime_error(
                "PL0 backend: neznamy cil procedury "
                + call.procedure
            );
        }

        instructions_.at(call.instructionIndex).argument =
            target->second;
    }

    pendingCalls_.clear();
}

std::vector<PL0Backend::Instruction> PL0Backend::generate(
    const ir::IRProgram& program
) {
    instructions_.clear();
    registerAddresses_.clear();
    variableAddresses_.clear();
    procedureAddresses_.clear();
    pendingCalls_.clear();
    labelAddresses_.clear();
    pendingJumps_.clear();

    const auto& main = program.mainProcedure();

    // Nejprve připravíme globální rámec.
    prepareProcedure(main);

    emit(OpCode::INT, 0, 0);

    generateProcedure(main);
    patchJumps();

    instructions_[0].argument = currentFrameAddress_;

    // Ukončení hlavního programu.
    emit(OpCode::RET, 0, 0);

    // Následují těla procedur.
    for (const auto& procedure : program.procedures()) {
        prepareProcedure(procedure);

        // Adresa začátku procedury je adresa její INT instrukce.
        procedureAddresses_[procedure.name] =
            static_cast<int>(instructions_.size());

        const std::size_t frameInstructionIndex =
            instructions_.size();

        emit(OpCode::INT, 0, 0);

        generateProcedure(procedure);
        patchJumps();

        instructions_[frameInstructionIndex].argument =
            currentFrameAddress_;
    }

    // Dopředná volání opravíme až po vygenerování všech procedur.
    patchCalls();

    return instructions_;
}

}