#pragma once

#include <cstddef>
#include <stdexcept>
#include <vector>

// Fixed-capacity FIFO ring buffer.
// push() rejects new elements when the buffer is full (no overwrite).
template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(std::size_t capacity)
        : buffer_(capacity), capacity_(capacity) {
        if (capacity == 0) {
            throw std::invalid_argument("RingBuffer capacity must be > 0");
        }
    }

    // Returns false if the buffer is full.
    bool push(const T& value) {
        if (size_ == capacity_) {
            return false;
        }
        buffer_[head_] = value;
        head_ = (head_ + 1) % capacity_;
        ++size_;
        return true;
    }

    // Returns false if the buffer is empty.
    bool pop(T& out) {
        if (size_ == 0) {
            return false;
        }
        out = buffer_[tail_];
        tail_ = (tail_ + 1) % capacity_;
        --size_;
        return true;
    }

    // Current number of elements in the buffer.
    std::size_t size() const {
        return size_;
    }

    std::size_t capacity() const { return capacity_; }
    bool empty() const { return size() == 0; }
    bool full() const { return size() == capacity_; }

private:
    std::vector<T> buffer_;
    std::size_t capacity_;
    std::size_t size_ = 0;  // number of elements currently stored
    std::size_t head_ = 0;  // next write position
    std::size_t tail_ = 0;  // next read position
    };
