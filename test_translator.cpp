#include "translator.h"
#include <gtest/gtest.h>

TEST(Translator, Precedence) {
    EXPECT_EQ(Translator::toPostfixString("2+3*4"), "2 3 4 * +");
    EXPECT_EQ(Translator::toPostfixString("(2+3)*4"), "2 3 + 4 *");
    EXPECT_DOUBLE_EQ(Translator::calculate("20 / 5 / 2 - 3"), -1);
}

TEST(Translator, Powers) {
    EXPECT_EQ(Translator::toPostfixString("2^3^2"), "2 3 2 ^ ^");
    EXPECT_DOUBLE_EQ(Translator::calculate("2^3^2"), 512);
    EXPECT_DOUBLE_EQ(Translator::calculate("-2^2"), -4);
    EXPECT_DOUBLE_EQ(Translator::calculate("(-2)^2"), 4);
    EXPECT_DOUBLE_EQ(Translator::calculate("2^-3"), 0.125);
    EXPECT_EQ(Translator::toPostfixString("2^-3"), "2 3 ~ ^");
}

TEST(Translator, DecimalAndUnarySigns) {
    Translator formula("-(.5 + 2.25) * -4");
    EXPECT_DOUBLE_EQ(formula.evaluate(), 11);
    formula.setExpression("--1e-2 + +1");
    EXPECT_DOUBLE_EQ(formula.evaluate(), 1.01);
}

TEST(Translator, InvalidInput) {
    for (auto s : {"", " ", "()", "2(3)", "(2)3", "2..1", "3 4", "a", "1/",
                   "(2+3", "2+3)", "2**3", ".", "1e", "~2", "2+*4"}) {
        EXPECT_THROW(Translator::toPostfixString(s), std::invalid_argument) << s;
    }
}

TEST(Translator, ArithmeticErrors) {
    EXPECT_THROW(Translator::calculate("2/(1-1)"), std::domain_error);
    EXPECT_THROW(Translator::calculate("(-1)^0.5"), std::domain_error);
    EXPECT_THROW(Translator::calculate("10^500"), std::overflow_error);
}

TEST(Translator, InvalidPostfix) {
    Queue<Translator::Token> q;
    q.push(Translator::Token(1));
    q.push(Translator::Token(2));
    EXPECT_THROW(Translator::evaluatePostfix(q), std::invalid_argument);
    q.clear();
    q.push(Translator::Token(Translator::TokenType::OPERATOR, '+'));
    EXPECT_THROW(Translator::evaluatePostfix(q), std::invalid_argument);
}
