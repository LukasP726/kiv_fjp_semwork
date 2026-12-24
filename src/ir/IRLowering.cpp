#include "IRLowering.h"

#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace ir {

IRProgram IRLowering::lower(const IRProgram& program) const {
    IRProgram lowered;

    auto& main = lowered.mainProcedure();
    main.name = program.mainProcedure().name;
    main.scopeId = program.mainProcedure().scopeId;
    main.instructions = program.mainProcedure().instructions;
    main.registerTypes = program.mainProcedure().registerTypes;
    main.nextRegister = program.mainProcedure().nextRegister;
    main.nextLabel = program.mainProcedure().nextLabel;

    lowerProcedure(main);

    for (const auto& source : program.procedures()) {
        auto& destination = lowered.addProcedure(
            source.name,
            source.scopeId
        );

        destination.instructions = source.instructions;
        destination.registerTypes = source.registerTypes;
        destination.nextRegister = source.nextRegister;
        destination.nextLabel = source.nextLabel;

        lowerProcedure(destination);
    }

    return lowered;
}

void IRLowering::lowerProcedure(IRProcedure& procedure) const {
    std::vector<IRInstruction> original =
        std::move(procedure.instructions);

    procedure.instructions.clear();

    std::unordered_set<std::string> usedNames;

    for (const auto& instruction : original) {
        if (const auto* declaration =
                std::get_if<DeclareVariable>(&instruction)) {
            usedNames.insert(declaration->symbol.name);
        }
    }

    std::size_t temporaryIndex = 0;

    const auto createTemporary = [&]() {
        std::string name;

        do {
            name = "__ir_lowering_temp_" +
                std::to_string(temporaryIndex++);
        } while (usedNames.find(name) != usedNames.end());

        usedNames.insert(name);

        return SymbolRef{
            procedure.scopeId,
            std::move(name)
        };
    };

    const auto constant = [&](long long value) {
        const VirtualRegister result =
            allocateRegister(procedure, semantic::Type::Integer);

        emit(
            procedure,
            LoadConstant{result, value}
        );

        return result;
    };

    const auto load = [&](const SymbolRef& symbol) {
        const VirtualRegister result =
            allocateRegister(procedure, semantic::Type::Integer);

        emit(
            procedure,
            LoadVariable{result, symbol}
        );

        return result;
    };

    const auto loadBoolean = [&](const SymbolRef& symbol) {
        const VirtualRegister result =
            allocateRegister(
                procedure,
                semantic::Type::Boolean
            );
    
        emit(
            procedure,
            LoadVariable{result, symbol}
        );
    
        return result;
    };

    const auto store = [&](
        const SymbolRef& symbol,
        VirtualRegister value
    ) {
        emit(
            procedure,
            StoreVariable{symbol, value}
        );
    };

    const auto binary = [&](
        BinaryOperator op,
        VirtualRegister left,
        VirtualRegister right,
        semantic::Type type = semantic::Type::Integer
    ) {
        const VirtualRegister result =
            allocateRegister(procedure, type);

        emit(
            procedure,
            BinaryOperation{
                op,
                result,
                left,
                right
            }
        );

        return result;
    };

    const auto negate = [&](VirtualRegister operand) {
        const VirtualRegister result =
            allocateRegister(procedure, semantic::Type::Integer);

        emit(
            procedure,
            UnaryOperation{
                UnaryOperator::Negate,
                result,
                operand
            }
        );

        return result;
    };

    const auto writeCharacter = [&](VirtualRegister value) {
        emit(
            procedure,
            WriteCharacter{value}
        );
    };
    
    const auto readCharacter = [&]() {
        const VirtualRegister result =
            allocateRegister(
                procedure,
                semantic::Type::Integer
            );
    
        emit(
            procedure,
            ReadCharacter{result}
        );
    
        return result;
    };
    
    const auto booleanConstant = [&](bool value) {
        const VirtualRegister result =
            allocateRegister(
                procedure,
                semantic::Type::Boolean
            );
    
        emit(
            procedure,
            LoadConstant{result, value}
        );
    
        return result;
    };
    
    const auto jumpIfFalse = [&](
        VirtualRegister condition,
        Label target
    ) {
        emit(
            procedure,
            JumpIfFalse{
                condition,
                target
            }
        );
    };
    
    const auto jump = [&](Label target) {
        emit(
            procedure,
            Jump{target}
        );
    };
    
    const auto defineLabel = [&](Label label) {
        emit(
            procedure,
            LabelDefinition{label}
        );
    };

    const auto emitRuntimeError = [&]() {
        const VirtualRegister one = constant(1);
        const VirtualRegister zero = constant(0);
    
        binary(
            BinaryOperator::Divide,
            one,
            zero
        );
    };

    for (const auto& instruction : original) {
        if (const auto* read =
                std::get_if<ReadInteger>(&instruction)) {
    
            const SymbolRef accumulator = createTemporary();
            const SymbolRef negative = createTemporary();
            const SymbolRef hasDigit = createTemporary();
    
            emit(
                procedure,
                DeclareVariable{
                    accumulator,
                    semantic::Type::Integer
                }
            );
    
            emit(
                procedure,
                DeclareVariable{
                    negative,
                    semantic::Type::Boolean
                }
            );
    
            emit(
                procedure,
                DeclareVariable{
                    hasDigit,
                    semantic::Type::Boolean
                }
            );
    
            const VirtualRegister zero = constant(0);
            const VirtualRegister falseValue = booleanConstant(false);
    
            store(accumulator, zero);
            store(negative, falseValue);
            store(hasDigit, falseValue);
    
            const VirtualRegister minusAscii = constant(45);
            const VirtualRegister plusAscii = constant(43);
    
            VirtualRegister character = readCharacter();
    
            const VirtualRegister isMinus = binary(
                BinaryOperator::Equal,
                character,
                minusAscii,
                semantic::Type::Boolean
            );
    
            const Label checkPlus = allocateLabel(procedure);
            const Label parseDigits = allocateLabel(procedure);
    
            jumpIfFalse(isMinus, checkPlus);
    
            store(negative, booleanConstant(true));
    
            character = readCharacter();
    
            jump(parseDigits);
    
            defineLabel(checkPlus);
    
            const VirtualRegister isPlus = binary(
                BinaryOperator::Equal,
                character,
                plusAscii,
                semantic::Type::Boolean
            );
    
            const Label afterSign = allocateLabel(procedure);
    
            jumpIfFalse(isPlus, afterSign);
    
            character = readCharacter();
    
            defineLabel(afterSign);
            defineLabel(parseDigits);
    
            // Zpracování číslic a ukončovacího znaku doplníme dále.
    
            emitRuntimeError();
    
            continue;
        }
    
        const auto* write =
            std::get_if<WriteInteger>(&instruction);
    
        if (write == nullptr) {
            emit(procedure, instruction);
            continue;
        }

        

        const SymbolRef number = createTemporary();
        const SymbolRef started = createTemporary();

        emit(
            procedure,
            DeclareVariable{
                number,
                semantic::Type::Integer
            }
        );

        emit(
            procedure,
            DeclareVariable{
                started,
                semantic::Type::Boolean
            }
        );

        const VirtualRegister zero = constant(0);
        const VirtualRegister ten = constant(10);
        const VirtualRegister fortyEight = constant(48);

        // Zachováme původní hodnotu v pomocné proměnné.
        store(number, write->value);

        // Záporná reprezentace umožňuje bezpečně pracovat s INT32_MIN.
        const VirtualRegister positive =
            binary(
                BinaryOperator::GreaterThan,
                write->value,
                zero,
                semantic::Type::Boolean
            );

        const Label normalizedLabel = allocateLabel(procedure);

        emit(
            procedure,
            JumpIfFalse{
                positive,
                normalizedLabel
            }
        );

        const VirtualRegister originalValue = load(number);
        const VirtualRegister negativeValue = negate(originalValue);

        store(number, negativeValue);

        emit(
            procedure,
            LabelDefinition{normalizedLabel}
        );

        // Záporná čísla dostanou na výstup znaménko '-'.
        const VirtualRegister negative =
            binary(
                BinaryOperator::LessThan,
                write->value,
                zero,
                semantic::Type::Boolean
            );

        const Label afterSign = allocateLabel(procedure);

        emit(
            procedure,
            JumpIfFalse{
                negative,
                afterSign
            }
        );

        const VirtualRegister minusCharacter = constant(45);
        writeCharacter(minusCharacter);

        emit(
            procedure,
            LabelDefinition{afterSign}
        );

        // Zatím nebyla vypsána žádná číslice.
        const VirtualRegister falseValue = allocateRegister(
            procedure,
            semantic::Type::Boolean
        );

        emit(
            procedure,
            LoadConstant{falseValue, false}
        );

        store(started, falseValue);

        // Desetinné pozice od 10^9 po 10^0.
        constexpr long long divisors[] = {
            1000000000LL,
            100000000LL,
            10000000LL,
            1000000LL,
            100000LL,
            10000LL,
            1000LL,
            100LL,
            10LL,
            1LL
        };

        for (std::size_t i = 0;
             i < sizeof(divisors) / sizeof(divisors[0]);
             ++i) {

            const VirtualRegister divisor =
                constant(divisors[i]);

            const VirtualRegister currentNumber = load(number);

            // q = number / divisor
            const VirtualRegister quotient =
                binary(
                    BinaryOperator::Divide,
                    currentNumber,
                    divisor
                );

            // q10 = q / 10
            const VirtualRegister quotientByTen =
                binary(
                    BinaryOperator::Divide,
                    quotient,
                    ten
                );

            // remainder = q - (q / 10) * 10
            const VirtualRegister product =
                binary(
                    BinaryOperator::Multiply,
                    quotientByTen,
                    ten
                );

            const VirtualRegister remainder =
                binary(
                    BinaryOperator::Subtract,
                    quotient,
                    product
                );

            // Číslice je záporná nebo nulová.
            const VirtualRegister digit =
                negate(remainder);

            const bool lastDigit =
                i + 1 == sizeof(divisors) / sizeof(divisors[0]);

            if (!lastDigit) {
                const VirtualRegister digitIsNonzero =
                    binary(
                        BinaryOperator::NotEqual,
                        digit,
                        zero,
                        semantic::Type::Boolean
                    );

                const VirtualRegister alreadyStarted =
                    allocateRegister(
                        procedure,
                        semantic::Type::Boolean
                    );

                emit(
                    procedure,
                    LoadVariable{
                        alreadyStarted,
                        started
                    }
                );

                const Label checkDigit = allocateLabel(procedure);
                const Label outputDigit = allocateLabel(procedure);
                const Label skipDigit = allocateLabel(procedure);

                // Pokud už jsme začali, vypíšeme i nulovou číslici.
                emit(
                    procedure,
                    JumpIfFalse{
                        alreadyStarted,
                        checkDigit
                    }
                );

                emit(
                    procedure,
                    Jump{outputDigit}
                );

                emit(
                    procedure,
                    LabelDefinition{checkDigit}
                );

                // Jinak vypíšeme pouze nenulovou číslici.
                emit(
                    procedure,
                    JumpIfFalse{
                        digitIsNonzero,
                        skipDigit
                    }
                );

                emit(
                    procedure,
                    LabelDefinition{outputDigit}
                );

                const VirtualRegister trueValue =
                    allocateRegister(
                        procedure,
                        semantic::Type::Boolean
                    );

                emit(
                    procedure,
                    LoadConstant{trueValue, true}
                );

                store(started, trueValue);

                const VirtualRegister asciiDigit =
                    binary(
                        BinaryOperator::Add,
                        digit,
                        fortyEight
                    );

                writeCharacter(asciiDigit);

                emit(
                    procedure,
                    LabelDefinition{skipDigit}
                );
            } else {
                // Poslední pozici vypíšeme vždy, aby se nula
                // správně reprezentovala alespoň jednou číslicí.
                const VirtualRegister asciiDigit =
                    binary(
                        BinaryOperator::Add,
                        digit,
                        fortyEight
                    );

                writeCharacter(asciiDigit);
            }
        }
    }
}

VirtualRegister IRLowering::allocateRegister(
    IRProcedure& procedure,
    semantic::Type type
) const {
    const VirtualRegister reg = procedure.nextRegister++;
    procedure.registerTypes.push_back(type);
    return reg;
}

Label IRLowering::allocateLabel(IRProcedure& procedure) const {
    return procedure.nextLabel++;
}

void IRLowering::emit(
    IRProcedure& procedure,
    IRInstruction instruction
) const {
    procedure.instructions.push_back(std::move(instruction));
}

}