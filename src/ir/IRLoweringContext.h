#pragma once

#include <string>
#include <unordered_set>

#include "IRProgram.h"

namespace ir {

class IRLoweringContext {
public:
    explicit IRLoweringContext(IRProcedure& procedure);

    SymbolRef createTemporary();

    VirtualRegister constant(long long value);
    VirtualRegister booleanConstant(bool value);

    VirtualRegister load(const SymbolRef& symbol);
    VirtualRegister loadBoolean(const SymbolRef& symbol);
    void store(const SymbolRef& symbol, VirtualRegister value);

    VirtualRegister binary(
        BinaryOperator op,
        VirtualRegister left,
        VirtualRegister right,
        semantic::Type type = semantic::Type::Integer
    );

    VirtualRegister negate(VirtualRegister operand);

    VirtualRegister readCharacter();
    void writeCharacter(VirtualRegister value);

    void jumpIfFalse(VirtualRegister condition, Label target);
    void jump(Label target);
    void defineLabel(Label label);

    Label allocateLabel();

    void declareVariable(
        const SymbolRef& symbol,
        semantic::Type type
    );

    void emit(IRInstruction instruction);

    void emitRuntimeError();

    IRProcedure& procedure();

private:
    VirtualRegister allocateRegister(semantic::Type type);

    IRProcedure& procedure_;
    std::unordered_set<std::string> usedNames_;
    std::size_t temporaryIndex_ = 0;
};

}