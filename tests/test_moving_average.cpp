#include <gtest/gtest.h>

#include <stdexcept>

#include "moving_average.hpp"

TEST(MovingAverage, ZeroWindowThrows) {
    EXPECT_THROW(MovingAverage<int>(0), std::invalid_argument);
    EXPECT_THROW(MovingAverage<double>(0), std::invalid_argument);
}

TEST(MovingAverage, StartsEmpty) {
    MovingAverage<int> avg(3);
    EXPECT_EQ(avg.count(), 0u);
}

TEST(MovingAverage, PartiallyFilledWindow) {
    MovingAverage<int> avg(5);
    EXPECT_DOUBLE_EQ(avg.add(2), 2.0);
    EXPECT_EQ(avg.count(), 1u);
    EXPECT_DOUBLE_EQ(avg.add(4), 3.0);
    EXPECT_EQ(avg.count(), 2u);
    EXPECT_DOUBLE_EQ(avg.add(9), 5.0);
    EXPECT_EQ(avg.count(), 3u);
}

TEST(MovingAverage, IntegerSamplesUseFloatingPointAverage) {
    MovingAverage<int> avg(4);
    avg.add(1);
    EXPECT_DOUBLE_EQ(avg.add(2), 1.5);
}

TEST(MovingAverage, FullSlidingWindow) {
    MovingAverage<int> avg(3);
    EXPECT_DOUBLE_EQ(avg.add(1), 1.0);
    EXPECT_DOUBLE_EQ(avg.add(2), 1.5);
    EXPECT_DOUBLE_EQ(avg.add(3), 2.0);  // window full: {1,2,3}
    EXPECT_EQ(avg.count(), 3u);

    EXPECT_DOUBLE_EQ(avg.add(4), 3.0);  // {2,3,4}
    EXPECT_EQ(avg.count(), 3u);
    EXPECT_DOUBLE_EQ(avg.add(5), 4.0);  // {3,4,5}
    EXPECT_DOUBLE_EQ(avg.add(12), 7.0); // {4,5,12}
    EXPECT_DOUBLE_EQ(avg.add(0), 17.0 / 3.0); // {5,12,0}
    EXPECT_EQ(avg.count(), 3u);
}

TEST(MovingAverage, SlidingWindowWrapsManyTimes) {
    MovingAverage<int> avg(4);
    for (int i = 1; i <= 100; ++i) {
        double result = avg.add(i);
        if (i < 4) {
            EXPECT_DOUBLE_EQ(result, (1 + i) / 2.0);
        } else {
            // Average of {i-3, i-2, i-1, i}.
            EXPECT_DOUBLE_EQ(result, i - 1.5);
        }
    }
    EXPECT_EQ(avg.count(), 4u);
}

TEST(MovingAverage, NegativeAndFloatingSamples) {
    MovingAverage<double> avg(2);
    EXPECT_DOUBLE_EQ(avg.add(-1.5), -1.5);
    EXPECT_DOUBLE_EQ(avg.add(2.5), 0.5);
    EXPECT_DOUBLE_EQ(avg.add(-4.0), -0.75);  // {2.5,-4.0}
}

TEST(MovingAverage, ResetEmptiesWindow) {
    MovingAverage<int> avg(3);
    avg.add(10);
    avg.add(20);
    avg.add(30);
    avg.add(40);
    ASSERT_EQ(avg.count(), 3u);

    avg.reset();
    EXPECT_EQ(avg.count(), 0u);

    // Old samples must not influence the average after reset.
    EXPECT_DOUBLE_EQ(avg.add(1), 1.0);
    EXPECT_EQ(avg.count(), 1u);
    EXPECT_DOUBLE_EQ(avg.add(3), 2.0);
    EXPECT_DOUBLE_EQ(avg.add(5), 3.0);
    EXPECT_DOUBLE_EQ(avg.add(7), 5.0);  // sliding still works: {3,5,7}
    EXPECT_EQ(avg.count(), 3u);
}

TEST(MovingAverage, ResetOnEmptyIsNoOp) {
    MovingAverage<int> avg(2);
    avg.reset();
    EXPECT_EQ(avg.count(), 0u);
    EXPECT_DOUBLE_EQ(avg.add(6), 6.0);
}

TEST(MovingAverage, WindowSizeOne) {
    MovingAverage<int> avg(1);
    EXPECT_DOUBLE_EQ(avg.add(7), 7.0);
    EXPECT_EQ(avg.count(), 1u);
    EXPECT_DOUBLE_EQ(avg.add(-3), -3.0);
    EXPECT_EQ(avg.count(), 1u);
    EXPECT_DOUBLE_EQ(avg.add(100), 100.0);
    EXPECT_EQ(avg.count(), 1u);

    avg.reset();
    EXPECT_EQ(avg.count(), 0u);
    EXPECT_DOUBLE_EQ(avg.add(42), 42.0);
}
