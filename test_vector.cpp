#include "translator.h"
#include <gtest/gtest.h>

TEST(Vector, ResizeAndCopy) {
    Vector<int> a(2, 3);
    auto b = a;
    b.resize(30, 7);
    b[0] = 4;
    EXPECT_EQ(a[0], 3);
    EXPECT_EQ(b.back(), 7);
    EXPECT_THROW(a.at(2), std::out_of_range);
}

TEST(Vector, EmptyAfterClear) {
    Vector<double> v;
    v.push_back(1.5);
    v.clear();
    EXPECT_TRUE(v.empty());
    EXPECT_THROW(v.pop_back(), std::out_of_range);
}
