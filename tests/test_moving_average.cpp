#include <gtest/gtest.h>

#include "moving_average.hpp"

// Test that constructing with window size 0 throws an exception.
TEST(MovingAverage, ZeroSizeThrows) {
    EXPECT_THROW(MovingAverage<int> ma(0), std::invalid_argument);
}

// Test behavior with window size 1.
TEST(MovingAverage, WindowSizeOne) {
    MovingAverage<int> ma(1);
    EXPECT_EQ(ma.count(), 0u);
    double avg = ma.add(5);
    EXPECT_DOUBLE_EQ(avg, 5.0);
    EXPECT_EQ(ma.count(), 1u);
    avg = ma.add(3);
    EXPECT_DOUBLE_EQ(avg, 3.0); // only the latest sample should count
    EXPECT_EQ(ma.count(), 1u);
}

// Test partially filled window.
TEST(MovingAverage, PartialFill) {
    MovingAverage<int> ma(3);
    EXPECT_EQ(ma.count(), 0u);
    double avg = ma.add(1);
    EXPECT_DOUBLE_EQ(avg, 1.0);
    EXPECT_EQ(ma.count(), 1u);
    avg = ma.add(3);
    EXPECT_DOUBLE_EQ(avg, (1 + 3) / 2.0);
    EXPECT_EQ(ma.count(), 2u);
}

// Test sliding window when full.
TEST(MovingAverage, FullSliding) {
    MovingAverage<int> ma(3);
    ma.add(1); // 1
    ma.add(2); // 1,2
    ma.add(3); // 1,2,3 -> avg 2
    EXPECT_DOUBLE_EQ(ma.add(4), (2 + 3 + 4) / 3.0); // 2,3,4
    EXPECT_EQ(ma.count(), 3u);
    EXPECT_DOUBLE_EQ(ma.add(5), (3 + 4 + 5) / 3.0); // 3,4,5
    EXPECT_EQ(ma.count(), 3u);
}

// Test reset functionality.
TEST(MovingAverage, Reset) {
    MovingAverage<int> ma(3);
    ma.add(1);
    ma.add(2);
    ma.add(3);
    EXPECT_DOUBLE_EQ(ma.add(4), (2 + 3 + 4) / 3.0);
    ma.reset();
    EXPECT_EQ(ma.count(), 0u);
    double avg = ma.add(10);
    EXPECT_DOUBLE_EQ(avg, 10.0);
    EXPECT_EQ(ma.count(), 1u);
    avg = ma.add(20);
    EXPECT_DOUBLE_EQ(avg, 15.0); // (10+20)/2
    EXPECT_EQ(ma.count(), 2u);
}

// Test with double values.
TEST(MovingAverage, DoubleType) {
    MovingAverage<double> ma(3);
    EXPECT_DOUBLE_EQ(ma.add(1.0), 1.0);
    EXPECT_DOUBLE_EQ(ma.add(2.0), 1.5);
    EXPECT_DOUBLE_EQ(ma.add(3.0), 2.0);
    EXPECT_DOUBLE_EQ(ma.add(4.0), 3.0);
    ma.reset();
    EXPECT_DOUBLE_EQ(ma.add(5.5), 5.5);
}

// Test negative values.
TEST(MovingAverage, NegativeValues) {
    MovingAverage<int> ma(3);
    ma.add(-1);
    ma.add(-2);
    ma.add(-3);
    EXPECT_DOUBLE_EQ(ma.add(-4), (-2 -3 -4) / 3.0);
}

