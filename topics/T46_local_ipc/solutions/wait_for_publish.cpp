#include <atomic>
#include <iostream>

int consume(const std::atomic<int>& ready, int value) {
  if (ready.load(std::memory_order_acquire) != 1) {
    return -1;
  }
  return value;
}

int main() {
  std::atomic<int> ready{0};
  int value = 0;
  if (consume(ready, value) != -1) {
    return 1;
  }
  value = 42;
  ready.store(1, std::memory_order_release);
  const int seen = consume(ready, value);
  std::cout << "seen=" << seen << '\n';
  return seen == 42 ? 0 : 1;
}
