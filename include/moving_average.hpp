#pragma once

#include <cstddef>
#include <stdexcept>

#include "ringbuffer.hpp"

// Simple moving average over the last `window` samples.
// The running sum is updated incrementally, so add() is O(1).
template <typename T>
class MovingAverage {
public:
    explicit MovingAverage(std::size_t window)
        : samples_(checked_window(window)) {}

    // Adds a sample, evicting the oldest one if the window is full,
    // and returns the average of the samples currently in the window.
    double add(T sample) {
        if (samples_.full()) {
            T oldest{};
            samples_.pop(oldest);
            sum_ -= static_cast<double>(oldest);
        }
        samples_.push(sample);
        sum_ += static_cast<double>(sample);
        return sum_ / static_cast<double>(samples_.size());
    }

    std::size_t count() const { return samples_.size(); }

    void reset() {
        T discarded{};
        while (samples_.pop(discarded)) {
        }
        sum_ = 0.0;
    }

private:
    static std::size_t checked_window(std::size_t window) {
        if (window == 0) {
            throw std::invalid_argument("MovingAverage window size must be > 0");
        }
        return window;
    }

    RingBuffer<T> samples_;
    double sum_ = 0.0;
};
