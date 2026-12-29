#include "IRValidator.h"

#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

namespace ir {

std::vector<std::string> IRValidator::validate(
    const IRProgram& program
) const {
    std::vector<std::string> errors;

    std::unordered_set<std::string> procedureNames;
    
    for (const auto& procedure : program.procedures()) {
        if (procedure.name.empty()) {
            errors.push_back(
                "Procedure name must not be empty"
            );
        }

        if (procedure.name == program.mainProcedure().name) {
            errors.push_back(
                "Procedure name is reserved for the main program: " +
                procedure.name
            );
        }
    
        if (!procedureNames.insert(procedure.name).second) {
            errors.push_back(
                "Duplicate procedure definition: " + procedure.name
            );
        }
    }
    
    auto validateCalls = [&](const IRProcedure& procedure) {
        const std::string prefix =
            "Procedure '" + procedure.name + "': ";
    
        for (const auto& instruction : procedure.instructions) {
            const auto* call = std::get_if<Call>(&instruction);
    
            if (call == nullptr) {
                continue;
            }
    
            const auto calleeIt = std::find_if(
                program.procedures().begin(),
                program.procedures().end(),
                [&](const IRProcedure& candidate) {
                    return candidate.name == call->procedure;
                }
            );
    
            if (calleeIt == program.procedures().end()) {
                errors.push_back(
                    prefix + "call to undefined procedure: " +
                    call->procedure
                );
                continue;
            }
    
            const IRProcedure& callee = *calleeIt;
    
            if (call->arguments.size() != callee.parameterTypes.size()) {
                errors.push_back(
                    prefix + "call to '" + call->procedure +
                    "' has incorrect argument count"
                );
            }
    
            const std::size_t count = std::min(
                call->arguments.size(),
                callee.parameterTypes.size()
            );
    
            for (std::size_t i = 0; i < count; ++i) {
                const VirtualRegister argument = call->arguments[i];
    
                if (argument >= procedure.registerTypes.size()) {
                    continue;
                }
    
                if (procedure.registerTypes[argument] !=
                    callee.parameterTypes[i]) {
                    errors.push_back(
                        prefix + "argument " + std::to_string(i + 1) +
                        " of call to '" + call->procedure +
                        "' has incorrect type"
                    );
                }
            }
    
            if (callee.returnType == semantic::Type::Void) {
                if (call->result.has_value()) {
                    errors.push_back(
                        prefix + "void procedure '" + call->procedure +
                        "' cannot produce a result"
                    );
                }
            } else {
                if (!call->result.has_value()) {
                    errors.push_back(
                        prefix + "function '" + call->procedure +
                        "' must produce a result"
                    );
                } else if (*call->result < procedure.registerTypes.size() &&
                           procedure.registerTypes[*call->result] !=
                               callee.returnType) {
                    errors.push_back(
                        prefix + "result type of call to '" +
                        call->procedure + "' does not match return type"
                    );
                }
            }
        }
    };
    
    validateCalls(program.mainProcedure());
    
    for (const auto& procedure : program.procedures()) {
        validateCalls(procedure);
    }
    
    validateProcedure(
        program.mainProcedure(),
        program.mainProcedure(),
        errors
    );
    
    for (const auto& procedure : program.procedures()) {
        validateProcedure(
            procedure,
            program.mainProcedure(),
            errors
        );
    }
    
    return errors;
}

void IRValidator::validateProcedure(
    const IRProcedure& procedure,
    const IRProcedure& mainProcedure,
    std::vector<std::string>& errors
) const {
    const std::string prefix =
        "Procedure '" + procedure.name + "': ";

    if (procedure.registerTypes.size() != procedure.nextRegister) {
        errors.push_back(
            prefix + "register metadata size does not match nextRegister"
        );
    }

    std::unordered_set<VirtualRegister> definedRegisters;
    std::unordered_map<VirtualRegister, std::size_t> registerDefinitions;
    std::vector<std::pair<VirtualRegister, std::size_t>> registerUses;
    std::unordered_map<Label, std::size_t> labelDefinitions;
    std::unordered_set<Label> labelReferences;

    struct BasicBlock {
        std::size_t start;
        std::size_t end;
    
        std::unordered_set<std::size_t> predecessors;
        std::unordered_set<std::size_t> successors;
    };
    
    std::vector<BasicBlock> basicBlocks;
    
    std::unordered_map<
    std::size_t,
    std::unordered_map<std::string, semantic::Type>
    > declaredVariables;

    // Procedury mohou přistupovat ke globálním proměnným,
    // jejichž scopeId odpovídá scopeId hlavního programu.
    if (&procedure != &mainProcedure) {
        for (const auto& instruction : mainProcedure.instructions) {
            const auto* declaration =
                std::get_if<DeclareVariable>(&instruction);

            if (declaration == nullptr ||
                declaration->symbol.scopeId != mainProcedure.scopeId) {
                continue;
            }

            declaredVariables[declaration->symbol.scopeId].emplace(
                declaration->symbol.name,
                declaration->type
            );
        }
    }


        // Registrace parametru procedury.
        if (procedure.parameters.size() != procedure.parameterTypes.size()) {
            errors.push_back(
                prefix + "parameter metadata size does not match parameter count"
            );
        } else {
            for (std::size_t i = 0; i < procedure.parameters.size(); ++i) {
                const auto& parameter = procedure.parameters[i];
                const auto type = procedure.parameterTypes[i];

                if (type != semantic::Type::Integer &&
                    type != semantic::Type::Boolean) {
                    errors.push_back(
                        prefix + "parameter has invalid type: " + parameter.name
                    );
                    continue;
                }

                auto& scopeVariables = declaredVariables[parameter.scopeId];

                const auto [it, inserted] =
                    scopeVariables.emplace(parameter.name, type);

                if (!inserted) {
                    errors.push_back(
                        prefix + "duplicate parameter declaration: " + parameter.name
                    );
                }
            }
        }

    for (const auto& instruction : procedure.instructions) {
        if (const auto* declaration =
                std::get_if<DeclareVariable>(&instruction)) {
                    if (declaration->type != semantic::Type::Integer &&
                        declaration->type != semantic::Type::Boolean) {
                    
                        errors.push_back(
                            prefix + "variable declaration has invalid type: " +
                            declaration->symbol.name
                        );
                    }
    
            auto& scopeVariables =
                declaredVariables[declaration->symbol.scopeId];
    
            const auto [it, inserted] =
                scopeVariables.emplace(
                    declaration->symbol.name,
                    declaration->type
                );
    
            if (!inserted) {
                errors.push_back(
                    prefix + "duplicate variable declaration: " +
                    declaration->symbol.name
                );
            }
        }
    }

    auto findDeclaredVariable = [&](const SymbolRef& symbol)
    -> const semantic::Type* {

    const auto scopeIt = declaredVariables.find(symbol.scopeId);

    if (scopeIt == declaredVariables.end()) {
        return nullptr;
    }

    const auto variableIt = scopeIt->second.find(symbol.name);

    if (variableIt == scopeIt->second.end()) {
        return nullptr;
    }

    return &variableIt->second;
    };

    std::size_t currentInstructionIndex = 0;

    auto validateRegister = [&](VirtualRegister reg) {
        if (reg >= procedure.nextRegister) {
            errors.push_back(
                prefix + "register index out of range: " +
                std::to_string(reg)
            );
            return;
        }

        registerUses.emplace_back(reg, currentInstructionIndex);
    };


    auto defineRegister = [&](VirtualRegister reg) {
        if (reg >= procedure.nextRegister) {
            errors.push_back(
                prefix + "register definition out of range: " +
                std::to_string(reg)
            );
            return;
        }
    
        if (!definedRegisters.insert(reg).second) {
            errors.push_back(
                prefix + "duplicate register definition: " +
                std::to_string(reg)
            );
            return;
        }
    
        registerDefinitions[reg] = currentInstructionIndex;
    };

    for (currentInstructionIndex = 0;
        currentInstructionIndex < procedure.instructions.size();
        ++currentInstructionIndex) {
   
       const auto& instruction =
           procedure.instructions[currentInstructionIndex];
   
       std::visit([&](const auto& op) {
            using T = std::decay_t<decltype(op)>;

            if constexpr (std::is_same_v<T, LoadConstant>) {
                defineRegister(op.result);
            
                if (op.result < procedure.registerTypes.size()) {
                    const auto expectedType =
                        std::holds_alternative<long long>(op.value)
                            ? semantic::Type::Integer
                            : semantic::Type::Boolean;
            
                    if (procedure.registerTypes[op.result] != expectedType) {
                        errors.push_back(
                            prefix + "LoadConstant value type does not match register type"
                        );
                    }
                }
            
            } else if constexpr (std::is_same_v<T, LoadVariable>) {
                defineRegister(op.result);
            
                const auto* variableType =
                    findDeclaredVariable(op.symbol);
            
                if (variableType == nullptr) {
                    errors.push_back(
                        prefix + "LoadVariable references undeclared variable: " +
                        op.symbol.name
                    );
                } else if (
                    op.result < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.result] != *variableType
                ) {
                    errors.push_back(
                        prefix + "LoadVariable result type does not match variable type"
                    );
                }

            } else if constexpr (std::is_same_v<T, StoreVariable>) {
                validateRegister(op.value);
            
                const auto* variableType =
                    findDeclaredVariable(op.symbol);
            
                if (variableType == nullptr) {
                    errors.push_back(
                        prefix + "StoreVariable references undeclared variable: " +
                        op.symbol.name
                    );
                } else if (
                    op.value < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.value] != *variableType
                ) {
                    errors.push_back(
                        prefix + "StoreVariable value type does not match variable type"
                    );
                }

            } else if constexpr (std::is_same_v<T, CopyValue>) {
                validateRegister(op.source);
                defineRegister(op.destination);
            
                if (
                    op.source < procedure.registerTypes.size() &&
                    op.destination < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.source] !=
                        procedure.registerTypes[op.destination]
                ) {
                    errors.push_back(
                        prefix + "CopyValue source and destination types do not match"
                    );
                }
            
            } else if constexpr (std::is_same_v<T, Phi>) {
                for (const auto& incoming : op.incoming) {
                    // Phi inputs are validated after all register definitions are collected.
                    labelReferences.insert(incoming.predecessor);
            
                    if (
                        incoming.value < procedure.registerTypes.size() &&
                        op.result < procedure.registerTypes.size() &&
                        procedure.registerTypes[incoming.value] !=
                            procedure.registerTypes[op.result]
                    ) {
                        errors.push_back(
                            prefix + "Phi input register type does not match result type"
                        );
                    }
                }
            
                defineRegister(op.result);
            
            } else if constexpr (std::is_same_v<T, BinaryOperation>) {
                validateRegister(op.left);
                validateRegister(op.right);
                defineRegister(op.result);
            
                if (
                    op.left < procedure.registerTypes.size() &&
                    op.right < procedure.registerTypes.size() &&
                    op.result < procedure.registerTypes.size()
                ) {
                    const auto leftType = procedure.registerTypes[op.left];
                    const auto rightType = procedure.registerTypes[op.right];
                    const auto resultType = procedure.registerTypes[op.result];
            
                    switch (op.op) {
                        case BinaryOperator::Add:
                        case BinaryOperator::Subtract:
                        case BinaryOperator::Multiply:
                        case BinaryOperator::Divide:
                            if (
                                leftType != semantic::Type::Integer ||
                                rightType != semantic::Type::Integer ||
                                resultType != semantic::Type::Integer
                            ) {
                                errors.push_back(
                                    prefix + "arithmetic operation requires Integer operands and result"
                                );
                            }
                            break;
            
                        case BinaryOperator::Equal:
                        case BinaryOperator::NotEqual:
                            if (
                                leftType != rightType ||
                                resultType != semantic::Type::Boolean
                            ) {
                                errors.push_back(
                                    prefix + "equality operation requires matching operand types and Boolean result"
                                );
                            }
                            break;
            
                        case BinaryOperator::LessThan:
                        case BinaryOperator::LessEqual:
                        case BinaryOperator::GreaterThan:
                        case BinaryOperator::GreaterEqual:
                            if (
                                leftType != semantic::Type::Integer ||
                                rightType != semantic::Type::Integer ||
                                resultType != semantic::Type::Boolean
                            ) {
                                errors.push_back(
                                    prefix + "relational operation requires Integer operands and Boolean result"
                                );
                            }
                            break;
                        default:
                            errors.push_back(
                                prefix + "BinaryOperation has invalid operator"
                            );
                            break;
                    }
                }

            } else if constexpr (std::is_same_v<T, UnaryOperation>) {
                validateRegister(op.operand);
                defineRegister(op.result);
            
                if (
                    op.operand < procedure.registerTypes.size() &&
                    op.result < procedure.registerTypes.size()
                ) {
                    const auto operandType =
                        procedure.registerTypes[op.operand];
            
                    const auto resultType =
                        procedure.registerTypes[op.result];
            
                    switch (op.op) {
                        case UnaryOperator::Negate:
                            if (
                                operandType != semantic::Type::Integer ||
                                resultType != semantic::Type::Integer
                            ) {
                                errors.push_back(
                                    prefix + "Negate requires Integer operand and result"
                                );
                            }
                            break;
            
                        case UnaryOperator::LogicalNot:
                            if (
                                operandType != semantic::Type::Boolean ||
                                resultType != semantic::Type::Boolean
                            ) {
                                errors.push_back(
                                    prefix + "LogicalNot requires Boolean operand and result"
                                );
                            }
                            break;
                        default:
                            errors.push_back(
                                prefix + "UnaryOperation has invalid operator"
                            );
                            break;
                    }
                }

            } else if constexpr (std::is_same_v<T, Jump>) {
                labelReferences.insert(op.target);

            } else if constexpr (std::is_same_v<T, JumpIfFalse>) {
                validateRegister(op.condition);
                labelReferences.insert(op.target);
            
                if (
                    op.condition < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.condition] != semantic::Type::Boolean
                ) {
                    errors.push_back(
                        prefix + "JumpIfFalse condition must have Boolean type"
                    );
                }

            } else if constexpr (std::is_same_v<T, WriteInteger>) {
                validateRegister(op.value);
 
                if (
                    op.value < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.value] != semantic::Type::Integer
                ) {
                    errors.push_back(
                        prefix + "WriteInteger value must have Integer type"
                    );
                }
 
            } else if constexpr (std::is_same_v<T, ReadInteger>) {
                const auto* variableType = findDeclaredVariable(op.target);
 
                if (variableType == nullptr) {
                    errors.push_back(
                        prefix + "ReadInteger references undeclared variable: " +
                        op.target.name
                    );
                } else if (*variableType != semantic::Type::Integer) {
                    errors.push_back(
                        prefix + "ReadInteger target must have Integer type"
                    );
                }
 
            } else if constexpr (std::is_same_v<T, ReadCharacter>) {
                defineRegister(op.result);
 
                if (
                    op.result < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.result] != semantic::Type::Integer
                ) {
                    errors.push_back(
                        prefix + "ReadCharacter result must have Integer type"
                    );
                }
 
            } else if constexpr (std::is_same_v<T, WriteCharacter>) {
                validateRegister(op.value);
            
                if (
                    op.value < procedure.registerTypes.size() &&
                    procedure.registerTypes[op.value] != semantic::Type::Integer
                ) {
                    errors.push_back(
                        prefix + "WriteCharacter value must have Integer type"
                    );
                }
            
            } else if constexpr (std::is_same_v<T, Call>) {
                for (const VirtualRegister argument : op.arguments) {
                    validateRegister(argument);
                }
            
                if (op.result.has_value()) {
                    defineRegister(*op.result);
                }
            
            } else if constexpr (std::is_same_v<T, Return>) {
                if (op.value.has_value()) {
                    validateRegister(*op.value);
            
                    if (*op.value < procedure.registerTypes.size()) {
                        const auto actualType =
                            procedure.registerTypes[*op.value];
            
                        if (procedure.returnType == semantic::Type::Void) {
                            errors.push_back(
                                prefix + "Void procedure cannot return a value"
                            );
                        } else if (actualType != procedure.returnType) {
                            errors.push_back(
                                prefix + "Return value type does not match procedure return type"
                            );
                        }
                    }
                } else if (procedure.returnType != semantic::Type::Void) {
                    errors.push_back(
                        prefix + "non-Void procedure must return a value"
                    );
                }
            
            } else if constexpr (std::is_same_v<T, LabelDefinition>) {
                ++labelDefinitions[op.label];
            }


        }, instruction);
    }

    for (const auto& [label, count] : labelDefinitions) {
        if (count != 1) {
            errors.push_back(
                prefix + "label defined multiple times: " +
                std::to_string(label)
            );
        }
    }

    for (const Label label : labelReferences) {
        if (label >= procedure.nextLabel) {
            errors.push_back(
                prefix + "label index out of range: " +
                std::to_string(label)
            );
        }

        if (labelDefinitions.count(label) == 0) {
            errors.push_back(
                prefix + "undefined label: " +
                std::to_string(label)
            );
        }
    }

    const std::size_t instructionCount =
    procedure.instructions.size();

    std::unordered_set<std::size_t> blockStarts;

    if (instructionCount > 0) {
        blockStarts.insert(0);
    }

    for (std::size_t i = 0; i < instructionCount; ++i) {
        const auto& instruction = procedure.instructions[i];

        if (std::holds_alternative<LabelDefinition>(instruction)) {
            blockStarts.insert(i);
        }

        if (
            std::holds_alternative<Jump>(instruction) ||
            std::holds_alternative<JumpIfFalse>(instruction) ||
            std::holds_alternative<Return>(instruction)
        ) {
            if (i + 1 < instructionCount) {
                blockStarts.insert(i + 1);
            }
        }
    }

    std::vector<std::size_t> sortedStarts(
        blockStarts.begin(),
        blockStarts.end()
    );

    std::sort(sortedStarts.begin(), sortedStarts.end());

    for (std::size_t i = 0; i < sortedStarts.size(); ++i) {
        const std::size_t start = sortedStarts[i];

        const std::size_t end =
            (i + 1 < sortedStarts.size())
                ? sortedStarts[i + 1]
                : instructionCount;

        basicBlocks.push_back(BasicBlock{
            start,
            end,
            {},
            {}
        });
    }

    std::vector<std::size_t> instructionToBlock(
        instructionCount,
        0
    );

    for (std::size_t blockIndex = 0;
        blockIndex < basicBlocks.size();
        ++blockIndex) {

        const auto& block = basicBlocks[blockIndex];

        for (std::size_t i = block.start; i < block.end; ++i) {
            instructionToBlock[i] = blockIndex;
        }
    }

    std::unordered_map<Label, std::size_t> labelToBlock;

    for (std::size_t blockIndex = 0;
        blockIndex < basicBlocks.size();
        ++blockIndex) {

        const auto& block = basicBlocks[blockIndex];

        for (std::size_t i = block.start; i < block.end; ++i) {
            if (const auto* label =
                    std::get_if<LabelDefinition>(
                        &procedure.instructions[i]
                    )) {

                labelToBlock[label->label] = blockIndex;
            }
        }
    }

    auto addEdge = [&](std::size_t from, std::size_t to) {
        basicBlocks[from].successors.insert(to);
        basicBlocks[to].predecessors.insert(from);
    };

    for (std::size_t blockIndex = 0;
        blockIndex < basicBlocks.size();
        ++blockIndex) {

        const auto& block = basicBlocks[blockIndex];

        if (block.start == block.end) {
            continue;
        }

        const auto& lastInstruction =
            procedure.instructions[block.end - 1];

        if (const auto* jump =
                std::get_if<Jump>(&lastInstruction)) {

            const auto target = labelToBlock.find(jump->target);

            if (target != labelToBlock.end()) {
                addEdge(blockIndex, target->second);
            }

        } else if (const auto* conditionalJump =
                    std::get_if<JumpIfFalse>(&lastInstruction)) {

            const auto target =
                labelToBlock.find(conditionalJump->target);

            if (target != labelToBlock.end()) {
                addEdge(blockIndex, target->second);
            }

            if (blockIndex + 1 < basicBlocks.size()) {
                addEdge(blockIndex, blockIndex + 1);
            }

        } else if (!std::holds_alternative<Return>(lastInstruction)) {

            if (blockIndex + 1 < basicBlocks.size()) {
                addEdge(blockIndex, blockIndex + 1);
            }
        }
    }

    std::unordered_set<std::size_t> reachableBlocks;

    if (!basicBlocks.empty()) {
        std::vector<std::size_t> worklist = {0};

        reachableBlocks.insert(0);

        while (!worklist.empty()) {
            const std::size_t current = worklist.back();
            worklist.pop_back();

            for (const std::size_t successor :
                basicBlocks[current].successors) {

                if (reachableBlocks.insert(successor).second) {
                    worklist.push_back(successor);
                }
            }
        }



        std::vector<std::unordered_set<std::size_t>> dominators(
            basicBlocks.size()
        );

        for (const std::size_t block : reachableBlocks) {
            if (block == 0) {
                dominators[block].insert(0);
            } else {
                dominators[block] = reachableBlocks;
            }
        }

        bool dominatorsChanged = true;

        while (dominatorsChanged) {
            dominatorsChanged = false;

            for (const std::size_t block : reachableBlocks) {
                if (block == 0) {
                    continue;
                }

                std::unordered_set<std::size_t> newDominators;
                bool firstPredecessor = true;

                for (const std::size_t predecessor :
                    basicBlocks[block].predecessors) {

                    if (reachableBlocks.count(predecessor) == 0) {
                        continue;
                    }

                    if (firstPredecessor) {
                        newDominators = dominators[predecessor];
                        firstPredecessor = false;
                    } else {
                        for (auto it = newDominators.begin();
                            it != newDominators.end();) {

                            if (dominators[predecessor].count(*it) == 0) {
                                it = newDominators.erase(it);
                            } else {
                                ++it;
                            }
                        }
                    }
                }

                newDominators.insert(block);

                if (newDominators != dominators[block]) {
                    dominators[block] = std::move(newDominators);
                    dominatorsChanged = true;
                }
            }
        }

        for (const auto& [reg, useIndex] : registerUses) {
            const auto definitionIt = registerDefinitions.find(reg);
        
            if (definitionIt == registerDefinitions.end()) {
                errors.push_back(
                    prefix + "register has no definition: " +
                    std::to_string(reg)
                );
                continue;
            }
        
            const std::size_t definitionIndex = definitionIt->second;
        
            const std::size_t definitionBlock =
                instructionToBlock[definitionIndex];
        
            const std::size_t useBlock =
                instructionToBlock[useIndex];
        
            if (reachableBlocks.count(useBlock) == 0) {
                continue;
            }
        
            if (reachableBlocks.count(definitionBlock) == 0) {
                errors.push_back(
                    prefix + "register definition is unreachable: " +
                    std::to_string(reg)
                );
                continue;
            }
        
            if (definitionBlock == useBlock) {
                if (definitionIndex >= useIndex) {
                    errors.push_back(
                        prefix + "register used before definition: " +
                        std::to_string(reg)
                    );
                }
            } else if (dominators[useBlock].count(definitionBlock) == 0) {
                errors.push_back(
                    prefix + "register definition does not dominate its use: " +
                    std::to_string(reg)
                );
            }
        }

        for (std::size_t instructionIndex = 0;
            instructionIndex < procedure.instructions.size();
            ++instructionIndex) {
    
        const auto* phi =
            std::get_if<Phi>(&procedure.instructions[instructionIndex]);
    
        if (phi == nullptr) {
            continue;
        }
    
        for (const auto& incoming : phi->incoming) {
            const auto definitionIt =
                registerDefinitions.find(incoming.value);
    
            const auto predecessorIt =
                labelToBlock.find(incoming.predecessor);
    
            // Chybějící definice a neplatné labely
            // jsou již kontrolovány v předchozích průchodech.
            if (definitionIt == registerDefinitions.end() ||
                predecessorIt == labelToBlock.end() ||
                incoming.value >= procedure.nextRegister) {
                continue;
            }
    
            const std::size_t definitionIndex =
                definitionIt->second;
    
            const std::size_t definitionBlock =
                instructionToBlock[definitionIndex];
    
            const std::size_t predecessorBlock =
                predecessorIt->second;
    
            if (reachableBlocks.count(predecessorBlock) == 0) {
                continue;
            }
    
            if (reachableBlocks.count(definitionBlock) == 0) {
                errors.push_back(
                    prefix + "Phi input register definition is unreachable: " +
                    std::to_string(incoming.value)
                );
                continue;
            }
    
            if (definitionBlock != predecessorBlock &&
                dominators[predecessorBlock].count(definitionBlock) == 0) {
    
                errors.push_back(
                    prefix + "Phi input register definition does not dominate "
                    "its predecessor: " +
                    std::to_string(incoming.value)
                );
            }
        }
    }

    for (const auto& block : basicBlocks) {
        bool encounteredNonPhi = false;

        for (std::size_t index = block.start;
            index < block.end;
            ++index) {

            const auto& instruction = procedure.instructions[index];

            if (std::holds_alternative<LabelDefinition>(instruction)) {
                continue;
            }

            if (std::holds_alternative<Phi>(instruction)) {
                if (encounteredNonPhi) {
                    errors.push_back(
                        prefix + "Phi instruction must appear at the beginning "
                        "of a basic block"
                    );
                }
            } else {
                encounteredNonPhi = true;
            }
        }
    }


    }

    for (std::size_t blockIndex = 0;
        blockIndex < basicBlocks.size();
        ++blockIndex) {

    const auto& block = basicBlocks[blockIndex];

    for (std::size_t i = block.start; i < block.end; ++i) {
        const auto* phi =
            std::get_if<Phi>(&procedure.instructions[i]);

        if (phi == nullptr) {
            continue;
        }

        std::unordered_set<std::size_t> incomingPredecessors;

        for (const auto& incoming : phi->incoming) {
            const auto predecessor =
                labelToBlock.find(incoming.predecessor);

            if (predecessor != labelToBlock.end()) {
                const std::size_t predecessorBlock =
                    predecessor->second;

                if (!incomingPredecessors.insert(predecessorBlock).second) {
                    errors.push_back(
                        prefix + "Phi contains duplicate predecessor: " +
                        std::to_string(incoming.predecessor)
                    );
                }

                if (block.predecessors.count(predecessorBlock) == 0) {
                    errors.push_back(
                        prefix +
                        "Phi predecessor is not an actual CFG predecessor: " +
                        std::to_string(incoming.predecessor)
                    );
                }
            }

            if (incoming.value >= procedure.nextRegister) {
                errors.push_back(
                    prefix + "Phi input register out of range: " +
                    std::to_string(incoming.value)
                );
            } else if (definedRegisters.count(incoming.value) == 0) {
                errors.push_back(
                    prefix + "Phi input register has no definition: " +
                    std::to_string(incoming.value)
                );
            }
        }

        for (const std::size_t predecessor : block.predecessors) {
            if (incomingPredecessors.count(predecessor) == 0) {
                errors.push_back(
                    prefix +
                    "Phi is missing an incoming value for a CFG predecessor"
                );
            }
        }
    }
    }

}

} // namespace ir