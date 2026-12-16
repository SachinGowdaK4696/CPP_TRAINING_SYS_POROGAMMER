#pragma once

#include "pipeline/frame.hpp"

#include <array>
#include <condition_variable>
#include <cstddef>
#include <mutex>

namespace pipeline {

template <std::size_t Capacity>
class BoundedQueue {
  static_assert(Capacity > 0, "queue capacity");

 public:
  bool try_push(const CanFrame& frame) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (closed_ || size_ == Capacity) {
      if (!closed_) {
        ++dropped_;
      }
      return false;
    }
    slots_[tail_] = frame;
    tail_ = (tail_ + 1) % Capacity;
    ++size_;
    cv_.notify_one();
    return true;
  }

  bool wait_pop(CanFrame& out) {
    std::unique_lock<std::mutex> lock(mutex_);
    cv_.wait(lock, [this] { return closed_ || size_ > 0; });
    if (size_ == 0) {
      return false;
    }
    out = slots_[head_];
    head_ = (head_ + 1) % Capacity;
    --size_;
    return true;
  }

  void close() {
    std::lock_guard<std::mutex> lock(mutex_);
    closed_ = true;
    cv_.notify_all();
  }

  int dropped() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return dropped_;
  }

 private:
  std::array<CanFrame, Capacity> slots_{};
  std::size_t head_ = 0;
  std::size_t tail_ = 0;
  std::size_t size_ = 0;
  int dropped_ = 0;
  bool closed_ = false;
  mutable std::mutex mutex_;
  std::condition_variable cv_;
};

}  // namespace pipeline
