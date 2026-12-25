#include "IRReadIntegerLowering.h"

namespace ir {

void IRReadIntegerLowering::lower(
    IRLoweringContext& context,
    const ReadInteger& instruction
) {
        const SymbolRef accumulator = context.createTemporary();
        const SymbolRef negative = context.createTemporary();
        const SymbolRef hasDigit = context.createTemporary();
        const SymbolRef characterValue = context.createTemporary();
        const SymbolRef digitValue =context.createTemporary();
        const SymbolRef limit = context.createTemporary();

        context.emit( DeclareVariable{
            accumulator,
            semantic::Type::Integer
        });

        context.emit( DeclareVariable{
            negative,
            semantic::Type::Boolean
        });

        context.emit( DeclareVariable{
            hasDigit,
            semantic::Type::Boolean
        });

        context.emit( DeclareVariable{
            characterValue,
            semantic::Type::Integer
        });

        context.emit( DeclareVariable{
            digitValue,
            semantic::Type::Integer
        });

        context.emit( DeclareVariable{
            limit,
            semantic::Type::Integer
        });

        const VirtualRegister zero = context.constant(0);
        const VirtualRegister falseValue = context.booleanConstant(false);

        context.store(accumulator, zero);
        context.store(negative, falseValue);
        context.store(hasDigit, falseValue);

        const VirtualRegister firstCharacter = context.readCharacter();
        context.store(characterValue, firstCharacter);

        const VirtualRegister minusAscii = context.constant(45);
        const VirtualRegister plusAscii = context.constant(43);

        const VirtualRegister initialCharacter = context.load(characterValue);

        const VirtualRegister isMinus = context.binary(
            BinaryOperator::Equal,
            initialCharacter,
            minusAscii,
            semantic::Type::Boolean
        );

        const Label checkPlus = context.allocateLabel();
        const Label digitLoop = context.allocateLabel();
        const Label checkTab = context.allocateLabel();
        const Label checkLineFeed = context.allocateLabel();
        const Label checkCarriageReturn = context.allocateLabel();
        const Label delimiterAccepted = context.allocateLabel();
        const Label invalidInput = context.allocateLabel();
        const Label safeToMultiply = context.allocateLabel();
        const Label finalizeNumber = context.allocateLabel();
        const Label positiveConversion = context.allocateLabel();
        const Label finishNumber = context.allocateLabel();

        context.jumpIfFalse(isMinus, checkPlus);

        context.store(negative, context.booleanConstant(true));

        const VirtualRegister afterMinus = context.readCharacter();
        context.store(characterValue, afterMinus);

        context.jump(digitLoop);

        context.defineLabel(checkPlus);

        const VirtualRegister characterAfterMinusCheck =
        context.load(characterValue);

        const VirtualRegister isPlus = context.binary(
            BinaryOperator::Equal,
            characterAfterMinusCheck,
            plusAscii,
            semantic::Type::Boolean
        );

        const Label afterSign = context.allocateLabel();

        context.jumpIfFalse(isPlus, afterSign);

        const VirtualRegister afterPlus = context.readCharacter();
        context.store(characterValue, afterPlus);

        context.defineLabel(afterSign);

        // Začátek zpracování číslic.
        context.defineLabel(digitLoop);

        const VirtualRegister currentCharacter = context.load(characterValue);

        const VirtualRegister fortyEight = context.constant(48);
        const VirtualRegister fiftySeven = context.constant(57);
        const VirtualRegister ten = context.constant(10);

        const VirtualRegister isAtLeastZero = context.binary(
            BinaryOperator::GreaterEqual,
            currentCharacter,
            fortyEight,
            semantic::Type::Boolean
        );

        const Label checkUpperBound = context.allocateLabel();

        context.jumpIfFalse(isAtLeastZero, checkTab);

        const VirtualRegister isAtMostNine = context.binary(
            BinaryOperator::LessEqual,
            currentCharacter,
            fiftySeven,
            semantic::Type::Boolean
        );

        context.jumpIfFalse(isAtMostNine, checkTab);

        // digit = character - '0'
        const VirtualRegister digit = context.binary(
            BinaryOperator::Subtract,
            currentCharacter,
            fortyEight
        );

        context.store(digitValue, digit);

        // limit = negative ? INT32_MIN : -INT32_MAX
        const VirtualRegister isNegative = context.loadBoolean(negative);

        const Label selectPositiveLimit = context.allocateLabel();
        const Label limitSelected = context.allocateLabel();

        context.jumpIfFalse(isNegative, selectPositiveLimit);

        const VirtualRegister negativeLimit =
        context.constant(-2147483647LL - 1);

        context.store(limit, negativeLimit);
        context.jump(limitSelected);

        context.defineLabel(selectPositiveLimit);

        const VirtualRegister positiveLimit =
        context.constant(-2147483647LL);

        context.store(limit, positiveLimit);

        context.defineLabel(limitSelected);

        // threshold = (limit + digit) / 10
        const VirtualRegister currentLimit = context.load(limit);
        const VirtualRegister currentDigit = context.load(digitValue);

        const VirtualRegister limitPlusDigit = context.binary(
            BinaryOperator::Add,
            currentLimit,
            currentDigit
        );

        const VirtualRegister threshold = context.binary(
            BinaryOperator::Divide,
            limitPlusDigit,
            ten
        );

        // Pokud accumulator < threshold, došlo by k přetečení.
        const VirtualRegister currentAccumulator = context.load(accumulator);

        const VirtualRegister overflow = context.binary(
            BinaryOperator::LessThan,
            currentAccumulator,
            threshold,
            semantic::Type::Boolean
        );

        context.jumpIfFalse(overflow, safeToMultiply);
        context.jump(invalidInput);

        context.defineLabel(safeToMultiply);

        // accumulator = accumulator * 10 - digit
        const VirtualRegister accumulatorBeforeMultiply =
        context.load(accumulator);

        const VirtualRegister multiplied = context.binary(
            BinaryOperator::Multiply,
            accumulatorBeforeMultiply,
            ten
        );

        const VirtualRegister digitToSubtract = context.load(digitValue);

        const VirtualRegister updatedAccumulator = context.binary(
            BinaryOperator::Subtract,
            multiplied,
            digitToSubtract
        );

        context.store(accumulator, updatedAccumulator);
        context.store(hasDigit, context.booleanConstant(true));

        const VirtualRegister nextCharacter = context.readCharacter();
        context.store(characterValue, nextCharacter);

        context.jump(digitLoop);

        // Aktuální znak není číslice. Kontrola oddělovačů.
        context.defineLabel(checkTab);

        const VirtualRegister characterForDelimiter = context.load(characterValue);
        const VirtualRegister space = context.constant(32);

        const VirtualRegister isSpace = context.binary(
            BinaryOperator::Equal,
            characterForDelimiter,
            space,
            semantic::Type::Boolean
        );

        const Label checkSpace = context.allocateLabel();

        context.jumpIfFalse(isSpace, checkSpace);
        context.jump(delimiterAccepted);

        context.defineLabel(checkSpace);

        const VirtualRegister characterForTab = context.load(characterValue);
        const VirtualRegister tab = context.constant(9);

        const VirtualRegister isTab = context.binary(
            BinaryOperator::Equal,
            characterForTab,
            tab,
            semantic::Type::Boolean
        );

        context.jumpIfFalse(isTab, checkLineFeed);
        context.jump(delimiterAccepted);

        context.defineLabel(checkLineFeed);

        const VirtualRegister characterForLineFeed =
        context.load(characterValue);

        const VirtualRegister lineFeed = context.constant(10);

        const VirtualRegister isLineFeed = context.binary(
            BinaryOperator::Equal,
            characterForLineFeed,
            lineFeed,
            semantic::Type::Boolean
        );

        context.jumpIfFalse(isLineFeed, checkCarriageReturn);
        context.jump(delimiterAccepted);

        context.defineLabel(checkCarriageReturn);

        const VirtualRegister characterForCarriageReturn =
        context.load(characterValue);

        const VirtualRegister carriageReturn = context.constant(13);

        const VirtualRegister isCarriageReturn = context.binary(
            BinaryOperator::Equal,
            characterForCarriageReturn,
            carriageReturn,
            semantic::Type::Boolean
        );

        context.jumpIfFalse(isCarriageReturn, invalidInput);

        // CR musí být následováno LF.
        const VirtualRegister followingCharacter = context.readCharacter();

        const VirtualRegister isFollowingLineFeed = context.binary(
            BinaryOperator::Equal,
            followingCharacter,
            lineFeed,
            semantic::Type::Boolean
        );

        context.jumpIfFalse(isFollowingLineFeed, invalidInput);
        context.jump(delimiterAccepted);

        // Oddělovač byl rozpoznán. Musíme mít alespoň jednu číslici.
        context.defineLabel(delimiterAccepted);

        const VirtualRegister digitWasRead = context.loadBoolean(hasDigit);

        context.jumpIfFalse(digitWasRead, invalidInput);
        context.jump(finalizeNumber);

        // Neplatný znak nebo přetečení.
        context.defineLabel(invalidInput);

        context.emitRuntimeError();
        context.jump(finishNumber);

        // Dokončení konverze.
        context.defineLabel(finalizeNumber);

        const VirtualRegister finalNegative = context.loadBoolean(negative);

        context.jumpIfFalse(finalNegative, positiveConversion);

        // Záporné číslo již máme ve správné reprezentaci.
        const VirtualRegister negativeResult = context.load(accumulator);

        context.store(instruction.target, negativeResult);
        context.jump(finishNumber);

        context.defineLabel(positiveConversion);

        // Kladné číslo převedeme z negativní reprezentace.
        const VirtualRegister negativeAccumulator = context.load(accumulator);
        const VirtualRegister positiveResult = context.negate(negativeAccumulator);

        context.store(instruction.target, positiveResult);

        context.defineLabel(finishNumber);
  
}

}