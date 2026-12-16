#include <array>
#include <atomic>
#include <cstddef>
#include <iostream>
#include <thread>

template <typename T, std::size_t N>
class SpscRing {
  static_assert(N >= 2 && (N & (N - 1)) == 0, "N must be a power of two");

 public:
  bool try_push(const T& value) {
    const std::size_t tail = tail_.load(std::memory_order_relaxed);
    const std::size_t next = (tail + 1) & (N - 1);
    if (next == head_.load(std::memory_order_acquire)) {
      return false;
    }
    slots_[tail] = value;
    tail_.store(next, std::memory_order_release);
    return true;
  }

  bool try_pop(T& out) {
    const std::size_t head = head_.load(std::memory_order_relaxed);
    if (head == tail_.load(std::memory_order_acquire)) {
      return false;
    }
    out = slots_[head];
    head_.store((head + 1) & (N - 1), std::memory_order_release);
    return true;
  }

 private:
  std::array<T, N> slots_{};
  alignas(64) std::atomic<std::size_t> head_{0};
  alignas(64) std::atomic<std::size_t> tail_{0};
};

int main() {
  SpscRing<int, 8> ring;
  constexpr int kCount = 1000;
  std::thread producer([&] {
    for (int value = 0; value < kCount; ++value) {
      while (!ring.try_push(value)) {
      }
    }
  });

  int sum = 0;
  int got = 0;
  while (got < kCount) {
    int value = 0;
    if (ring.try_pop(value)) {
      sum += value;
      ++got;
    }
  }
  producer.join();
  std::cout << "sum=" << sum << '\n';
  return (got == kCount && sum == (kCount * (kCount - 1)) / 2) ? 0 : 1;
}
