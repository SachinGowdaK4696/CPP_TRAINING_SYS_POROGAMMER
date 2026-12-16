#include <atomic>
#include <iostream>
#include <thread>

int main() {
  std::atomic<int> counter{0};
  auto add = [&counter] {
    for (int i = 0; i < 1000; ++i) {
      counter.fetch_add(1, std::memory_order_relaxed);
    }
  };
  std::thread left(add);
  std::thread right(add);
  left.join();
  right.join();
  const int total = counter.load(std::memory_order_relaxed);
  std::cout << "total=" << total << '\n';
  return total == 2000 ? 0 : 1;
}
