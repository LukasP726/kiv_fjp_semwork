#include "IRLoweringContext.h"

#include <utility>

namespace ir {

IRLoweringContext::IRLoweringContext(IRProcedure& procedure)
    : procedure_(procedure) {

    for (const auto& instruction : procedure_.instructions) {
        if (const auto* declaration =
                std::get_if<DeclareVariable>(&instruction)) {
            usedNames_.insert(declaration->symbol.name);
        }
    }
}

SymbolRef IRLoweringContext::createTemporary() {
    std::string name;

    do {
        name = "__ir_lowering_temp_" +
            std::to_string(temporaryIndex_++);
    } while (usedNames_.find(name) != usedNames_.end());

    usedNames_.insert(name);

    return SymbolRef{
        procedure_.scopeId,
        std::move(name)
    };
}

VirtualRegister IRLoweringContext::allocateRegister(
    semantic::Type type
) {
    const VirtualRegister reg = procedure_.nextRegister++;
    procedure_.registerTypes.push_back(type);
    return reg;
}

VirtualRegister IRLoweringContext::constant(long long value) {
    const VirtualRegister result =
        allocateRegister(semantic::Type::Integer);

    emit(LoadConstant{result, value});
    return result;
}

VirtualRegister IRLoweringContext::booleanConstant(bool value) {
    const VirtualRegister result =
        allocateRegister(semantic::Type::Boolean);

    emit(LoadConstant{result, value});
    return result;
}

VirtualRegister IRLoweringContext::load(const SymbolRef& symbol) {
    const VirtualRegister result =
        allocateRegister(semantic::Type::Integer);

    emit(LoadVariable{result, symbol});
    return result;
}

VirtualRegister IRLoweringContext::loadBoolean(
    const SymbolRef& symbol
) {
    const VirtualRegister result =
        allocateRegister(semantic::Type::Boolean);

    emit(LoadVariable{result, symbol});
    return result;
}

void IRLoweringContext::store(
    const SymbolRef& symbol,
    VirtualRegister value
) {
    emit(StoreVariable{symbol, value});
}

VirtualRegister IRLoweringContext::binary(
    BinaryOperator op,
    VirtualRegister left,
    VirtualRegister right,
    semantic::Type type
) {
    const VirtualRegister result = allocateRegister(type);

    emit(BinaryOperation{
        op,
        result,
        left,
        right
    });

    return result;
}

VirtualRegister IRLoweringContext::negate(
    VirtualRegister operand
) {
    const VirtualRegister result =
        allocateRegister(semantic::Type::Integer);

    emit(UnaryOperation{
        UnaryOperator::Negate,
        result,
        operand
    });

    return result;
}

VirtualRegister IRLoweringContext::readCharacter() {
    const VirtualRegister result =
        allocateRegister(semantic::Type::Integer);

    emit(ReadCharacter{result});
    return result;
}

void IRLoweringContext::writeCharacter(VirtualRegister value) {
    emit(WriteCharacter{value});
}

void IRLoweringContext::jumpIfFalse(
    VirtualRegister condition,
    Label target
) {
    emit(JumpIfFalse{condition, target});
}

void IRLoweringContext::jump(Label target) {
    emit(Jump{target});
}

void IRLoweringContext::defineLabel(Label label) {
    emit(LabelDefinition{label});
}

Label IRLoweringContext::allocateLabel() {
    return procedure_.nextLabel++;
}

void IRLoweringContext::declareVariable(
    const SymbolRef& symbol,
    semantic::Type type
) {
    emit(DeclareVariable{symbol, type});
}

void IRLoweringContext::emit(IRInstruction instruction) {
    procedure_.instructions.push_back(std::move(instruction));
}

IRProcedure& IRLoweringContext::procedure() {
    return procedure_;
}

void IRLoweringContext::emitRuntimeError() {
    const VirtualRegister one = constant(1);
    const VirtualRegister zero = constant(0);

    binary(
        BinaryOperator::Divide,
        one,
        zero
    );
}

}