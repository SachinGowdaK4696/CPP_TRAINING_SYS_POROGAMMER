#pragma once

#include "pipeline/decoder.hpp"
#include "pipeline/queue.hpp"

#include <cstdint>
#include <thread>
#include <utility>

namespace pipeline {

class Pipeline {
 public:
  Pipeline() = default;
  Pipeline(const Pipeline&) = delete;
  Pipeline& operator=(const Pipeline&) = delete;

  ~Pipeline() { stop(); }

  void start() {
    if (worker_.joinable()) {
      return;
    }
    worker_ = std::thread([this] { run(); });
  }

  bool submit(const CanFrame& frame) { return queue_.try_push(frame); }

  void stop() {
    queue_.close();
    if (worker_.joinable()) {
      worker_.join();
    }
  }

  int dropped() const { return queue_.dropped(); }
  std::uint64_t decoded() const { return decoded_; }
  std::uint64_t rejected() const { return rejected_; }

 private:
  void run() {
    CanFrame frame;
    while (queue_.wait_pop(frame)) {
      if (decode_wheel_speed(frame).ok) {
        ++decoded_;
      } else {
        ++rejected_;
      }
    }
  }

  BoundedQueue<8> queue_;
  std::thread worker_;
  std::uint64_t decoded_ = 0;
  std::uint64_t rejected_ = 0;
};

}  // namespace pipeline
