#pragma once
#include <array>
#include <cstddef>

// Diagnostic samples stay in chronological order without allocating in the VR loop.
template <typename T, std::size_t Capacity> class MotionHistory {
    static_assert(Capacity > 0);
    std::array<T, Capacity> samples_{};
    std::size_t next_ = 0, size_ = 0;

  public:
    void push_back(const T &sample) {
        samples_[next_] = sample;
        next_ = (next_ + 1) % Capacity;
        if (size_ < Capacity)
            ++size_;
    }
    std::size_t size() const { return size_; }
    const T &operator[](std::size_t index) const {
        return samples_[(next_ + Capacity - size_ + index) % Capacity];
    }
    const T &back() const { return (*this)[size_ - 1]; }
};
