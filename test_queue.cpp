#include "translator.h"
#include <gtest/gtest.h>

TEST(Queue, WrapAndGrow) {
    Queue<int> q(3);
    for (int i = 0; i < 3; ++i) q.push(i);
    EXPECT_EQ(q.pop(), 0);
    q.push(3);
    EXPECT_EQ(q.capacity(), 3u);
    q.push(4);
    EXPECT_EQ(q.front(), 1);
    EXPECT_EQ(q.back(), 4);
    for (int i = 1; i <= 4; ++i) EXPECT_EQ(q.pop(), i);
}

TEST(Queue, ReuseAfterClear) {
    Queue<int> q(0);
    q.push(8);
    q.clear();
    EXPECT_THROW(q.pop(), std::out_of_range);
    q.push(9);
    EXPECT_EQ(q.pop(), 9);
}
