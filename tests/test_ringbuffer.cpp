#include <gtest/gtest.h>

#include "ringbuffer.hpp"

TEST(RingBuffer, StartsEmpty) {
    RingBuffer<int> rb(3);
    EXPECT_TRUE(rb.empty());
    EXPECT_FALSE(rb.full());
    EXPECT_EQ(rb.size(), 0u);
    EXPECT_EQ(rb.capacity(), 3u);
}

TEST(RingBuffer, ZeroCapacityThrows) {
    EXPECT_THROW(RingBuffer<int>(0), std::invalid_argument);
}

TEST(RingBuffer, PushPopFifoOrder) {
    RingBuffer<int> rb(3);
    ASSERT_TRUE(rb.push(1));
    ASSERT_TRUE(rb.push(2));
    int v = 0;
    ASSERT_TRUE(rb.pop(v));
    EXPECT_EQ(v, 1);
    ASSERT_TRUE(rb.pop(v));
    EXPECT_EQ(v, 2);
    EXPECT_TRUE(rb.empty());
}

TEST(RingBuffer, BecomesFullAtCapacity) {
    RingBuffer<int> rb(3);
    rb.push(1);
    rb.push(2);
    rb.push(3);
    EXPECT_EQ(rb.size(), 3u);
    EXPECT_TRUE(rb.full());
}

TEST(RingBuffer, RejectsPushWhenFull) {
    RingBuffer<int> rb(2);
    ASSERT_TRUE(rb.push(1));
    ASSERT_TRUE(rb.push(2));
    EXPECT_FALSE(rb.push(3));
    int v = 0;
    rb.pop(v);
    EXPECT_EQ(v, 1);  // oldest element must not have been overwritten
}

TEST(RingBuffer, WrapsAround) {
    RingBuffer<int> rb(3);
    int v = 0;
    for (int i = 0; i < 10; ++i) {
        ASSERT_TRUE(rb.push(i));
        ASSERT_TRUE(rb.pop(v));
        EXPECT_EQ(v, i);
    }
    EXPECT_TRUE(rb.empty());
}

TEST(RingBuffer, PopFromEmptyFails) {
    RingBuffer<int> rb(2);
    int v = 42;
    EXPECT_FALSE(rb.pop(v));
    EXPECT_EQ(v, 42);  // output untouched
}
