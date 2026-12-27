#include "translator.h"
#include <gtest/gtest.h>

TEST(Stack, LastInFirstOut) {
    Stack<int> s;
    for (int i = 0; i < 100; ++i) s.push(i);
    for (int i = 99; i >= 0; --i) EXPECT_EQ(s.pop(), i);
    EXPECT_THROW(s.top(), std::out_of_range);
    EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(Stack, IndependentCopies) {
    Stack<int> s;
    s.push(8);
    auto copy = s;
    copy.clear();
    EXPECT_EQ(s.top(), 8);
    EXPECT_TRUE(copy.empty());
}
