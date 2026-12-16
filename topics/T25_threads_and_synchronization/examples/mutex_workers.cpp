#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

int main() {
  std::mutex mutex;
  int counter = 0;
  std::vector<std::thread> workers;
  workers.reserve(2);
  for (int n = 0; n < 2; ++n) {
    workers.emplace_back([&mutex, &counter] {
      for (int i = 0; i < 1000; ++i) {
        std::lock_guard<std::mutex> lock(mutex);
        ++counter;
      }
    });
  }
  for (std::thread& worker : workers) {
    worker.join();
  }
  std::cout << "counter=" << counter << '\n';
  return counter == 2000 ? 0 : 1;
}
