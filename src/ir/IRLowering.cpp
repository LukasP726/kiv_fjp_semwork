#include "IRLowering.h"

#include <string>
#include <unordered_set>
#include <utility>
#include <vector>
#include "IRLoweringContext.h"
#include "IRReadIntegerLowering.h"

namespace ir {

IRProgram IRLowering::lower(const IRProgram& program) const {
    IRProgram lowered;

    auto& main = lowered.mainProcedure();
    main.name = program.mainProcedure().name;
    main.scopeId = program.mainProcedure().scopeId;
    main.parameters = program.mainProcedure().parameters;
    main.parameterTypes = program.mainProcedure().parameterTypes;
    main.returnType = program.mainProcedure().returnType;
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
        destination.parameters = source.parameters;
        destination.parameterTypes = source.parameterTypes;
        destination.returnType = source.returnType;
        destination.registerTypes = source.registerTypes;
        destination.nextRegister = source.nextRegister;
        destination.nextLabel = source.nextLabel;

        lowerProcedure(destination);
    }

    return lowered;
}

void IRLowering::lowerProcedure(IRProcedure& procedure) const {
    IRLoweringContext context(procedure);

    std::vector<IRInstruction> original =
        std::move(procedure.instructions);

    procedure.instructions.clear();

    for (const auto& instruction : original) {
        if (const auto* read =
            std::get_if<ReadInteger>(&instruction)) {
            IRReadIntegerLowering::lower(context, *read);

            continue;
        }
    
    
        const auto* write =
            std::get_if<WriteInteger>(&instruction);
    
        if (write == nullptr) {
            context.emit( instruction);
            continue;
        }

        

        const SymbolRef number = context.createTemporary();
        const SymbolRef started = context.createTemporary();

        context.emit(
            DeclareVariable{
                number,
                semantic::Type::Integer
            }
        );

        context.emit(
            DeclareVariable{
                started,
                semantic::Type::Boolean
            }
        );

        const VirtualRegister zero = context.constant(0);
        const VirtualRegister ten = context.constant(10);
        const VirtualRegister fortyEight = context.constant(48);

        // Zachováme původní hodnotu v pomocné proměnné.
        context.store(number, write->value);

        // Záporná reprezentace umožňuje bezpečně pracovat s INT32_MIN.
        const VirtualRegister positive =
            context.binary(
                BinaryOperator::GreaterThan,
                write->value,
                zero,
                semantic::Type::Boolean
            );

        const Label normalizedLabel = context.allocateLabel();

        context.emit(
            JumpIfFalse{
                positive,
                normalizedLabel
            }
        );

        const VirtualRegister originalValue = context.load(number);
        const VirtualRegister negativeValue = context.negate(originalValue);

        context.store(number, negativeValue);

        context.emit(
            LabelDefinition{normalizedLabel}
        );

        // Záporná čísla dostanou na výstup znaménko '-'.
        const VirtualRegister negative =
        context.binary(
                BinaryOperator::LessThan,
                write->value,
                zero,
                semantic::Type::Boolean
            );

        const Label afterSign = context.allocateLabel();

        context.emit(
            JumpIfFalse{
                negative,
                afterSign
            }
        );

        const VirtualRegister minusCharacter = context.constant(45);
        context.writeCharacter(minusCharacter);

        context.emit(
            LabelDefinition{afterSign}
        );

        const VirtualRegister falseValue =
        context.booleanConstant(false);
    
        context.store(started, falseValue);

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
            context.constant(divisors[i]);

            const VirtualRegister currentNumber = context.load(number);

            // q = number / divisor
            const VirtualRegister quotient =
                context.binary(
                    BinaryOperator::Divide,
                    currentNumber,
                    divisor
                );

            // q10 = q / 10
            const VirtualRegister quotientByTen =
                context.binary(
                    BinaryOperator::Divide,
                    quotient,
                    ten
                );

            // remainder = q - (q / 10) * 10
            const VirtualRegister product =
            context.binary(
                    BinaryOperator::Multiply,
                    quotientByTen,
                    ten
                );

            const VirtualRegister remainder =
            context.binary(
                    BinaryOperator::Subtract,
                    quotient,
                    product
                );

            // Číslice je záporná nebo nulová.
            const VirtualRegister digit =
            context.negate(remainder);

            const bool lastDigit =
                i + 1 == sizeof(divisors) / sizeof(divisors[0]);

            if (!lastDigit) {
                const VirtualRegister digitIsNonzero =
                context.binary(
                        BinaryOperator::NotEqual,
                        digit,
                        zero,
                        semantic::Type::Boolean
                    );

                const VirtualRegister alreadyStarted =
                context.loadBoolean(started);

                const Label checkDigit = context.allocateLabel();
                const Label outputDigit = context.allocateLabel();
                const Label skipDigit = context.allocateLabel();

                // Pokud už jsme začali, vypíšeme i nulovou číslici.
                context.emit(
                    JumpIfFalse{
                        alreadyStarted,
                        checkDigit
                    }
                );

                context.emit(
                    Jump{outputDigit}
                );

                context.emit(
                    LabelDefinition{checkDigit}
                );

                // Jinak vypíšeme pouze nenulovou číslici.
                context.emit(
                    JumpIfFalse{
                        digitIsNonzero,
                        skipDigit
                    }
                );

                context.emit(
                    LabelDefinition{outputDigit}
                );

            const VirtualRegister trueValue =
            context.booleanConstant(true);
            
            context.store(started, trueValue);

                const VirtualRegister asciiDigit =
                context.binary(
                        BinaryOperator::Add,
                        digit,
                        fortyEight
                    );

                context.writeCharacter(asciiDigit);

                context.emit(
                    LabelDefinition{skipDigit}
                );
            } else {
                // Poslední pozici vypíšeme vždy, aby se nula
                // správně reprezentovala alespoň jednou číslicí.
                const VirtualRegister asciiDigit =
                context.binary(
                        BinaryOperator::Add,
                        digit,
                        fortyEight
                    );

                    context.writeCharacter(asciiDigit);
            }
        }
    }
}





}