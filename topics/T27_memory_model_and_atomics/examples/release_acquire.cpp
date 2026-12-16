#include <atomic>
#include <iostream>
#include <thread>

int main() {
  int payload = 0;
  std::atomic<int> ready{0};

  std::thread writer([&] {
    payload = 42;
    ready.store(1, std::memory_order_release);
  });

  int seen = 0;
  std::thread reader([&] {
    while (ready.load(std::memory_order_acquire) == 0) {
    }
    seen = payload;
  });

  writer.join();
  reader.join();
  std::cout << "seen=" << seen << '\n';
  return seen == 42 ? 0 : 1;
}
