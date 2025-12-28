#include <gtest/gtest.h>
#include "calculator.h"

TEST(CalculatorTest, SimpleArithmetic) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate("8+6"), "14");
    EXPECT_EQ(calc.evaluate("9-5"), "4");
    EXPECT_EQ(calc.evaluate("7*8"), "56");
    EXPECT_EQ(calc.evaluate("9/3"), "3");
}

TEST(CalculatorTest, OperatorPrecedence) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate("5+6*2"), "17");
    EXPECT_EQ(calc.evaluate("9-6/3"), "7");
    EXPECT_EQ(calc.evaluate("5/5+4"), "5");
    EXPECT_EQ(calc.evaluate("4*5-3*2"), "14");
}

TEST(CalculatorTest, Parentheses) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate("(6+4)*3"), "30");
    EXPECT_EQ(calc.evaluate("5/(3+2)"), "1");
    EXPECT_EQ(calc.evaluate("(7+3)*(2+4)"), "60");
    EXPECT_EQ(calc.evaluate("((3+2)*6)-4"), "26");
}

TEST(CalculatorTest, DivisionByZero) {
    Calculator calc;
    EXPECT_THROW(calc.evaluate("7/0"), runtime_error);
    EXPECT_THROW(calc.evaluate("5/(6-6)"), runtime_error);
    EXPECT_THROW(calc.evaluate("(9+3)/(4-4)"), runtime_error);
}


TEST(CalculatorTest, ComplexExpressions) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate("2+3*4-8/2"), "10");
    EXPECT_EQ(calc.evaluate("(2+3)*(4+5)"), "45");
    EXPECT_EQ(calc.evaluate("5/5+3*2"), "7");
    EXPECT_EQ(calc.evaluate("(9-5)*(8/2)"), "16");
}

TEST(CalculatorTest, EdgeCases) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate("0+5"), "5");
    EXPECT_EQ(calc.evaluate("5*0"), "0");
    EXPECT_EQ(calc.evaluate("5/1"), "5");
    EXPECT_EQ(calc.evaluate("1*1*1*1"), "1");
    EXPECT_EQ(calc.evaluate("0/5"), "0");
}

TEST(CalculatorTest, SpacesInExpression) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate(" 5 + 3 "), "8");
    EXPECT_EQ(calc.evaluate("3 - 2 "), "1");
    EXPECT_EQ(calc.evaluate(" 4*2"), "8");
    EXPECT_EQ(calc.evaluate(" 9/ 3 "), "3");
}

TEST(CalculatorTest, AdvancedPrecedence) {
    Calculator calc;
    EXPECT_EQ(calc.evaluate("3+4*2+1"), "12");
    EXPECT_EQ(calc.evaluate("4/2+3*2"), "8");
    EXPECT_EQ(calc.evaluate("8-2*3+1"), "3");
}
