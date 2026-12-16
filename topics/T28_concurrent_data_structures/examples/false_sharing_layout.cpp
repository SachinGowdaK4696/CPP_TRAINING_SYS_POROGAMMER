#include <atomic>
#include <iostream>
#include <thread>

struct Counters {
  alignas(64) std::atomic<int> left{0};
  alignas(64) std::atomic<int> right{0};
};

int main() {
  Counters counters;
  std::thread left([&] {
    for (int i = 0; i < 1000; ++i) {
      counters.left.fetch_add(1, std::memory_order_relaxed);
    }
  });
  std::thread right([&] {
    for (int i = 0; i < 1000; ++i) {
      counters.right.fetch_add(1, std::memory_order_relaxed);
    }
  });
  left.join();
  right.join();
  std::cout << "left=" << counters.left.load() << " right=" << counters.right.load() << '\n';
  return (counters.left.load() == 1000 && counters.right.load() == 1000) ? 0 : 1;
}
