#pragma once

#include "ringbuffer.hpp"
#include <cstddef>
#include <stdexcept>

// A moving average calculator using a fixed-size ring buffer.
// Maintains a running sum for O(1) average calculation.

template <typename T>
class MovingAverage {
public:
    explicit MovingAverage(std::size_t windowSize) : capacity_(windowSize), buffer_(capacity_), sum_(0.0) {
        if (windowSize == 0) {
            throw std::invalid_argument("MovingAverage window size must be > 0");
        }
    }

    // Adds a sample and returns the current average of samples in the window.
    // If the buffer is full, the oldest sample is removed before adding the new one.
    double add(const T& sample) {
        if (buffer_.full()) {
            T oldest;
            buffer_.pop(oldest);
            sum_ -= static_cast<double>(oldest);
        }
        buffer_.push(sample);
        sum_ += static_cast<double>(sample);
        return sum_ / static_cast<double>(buffer_.size());
    }

    // Returns the number of samples currently stored in the window.
    std::size_t count() const {
        return buffer_.size();
    }

    // Clears the window, resetting the running sum.
    void reset() {
        buffer_ = RingBuffer<T>(capacity_);
        sum_ = 0.0;
    }

private:
    std::size_t capacity_;
    RingBuffer<T> buffer_;
    double sum_;
};

