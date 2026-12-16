#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

int main() {
  std::mutex mutex;
  std::condition_variable cv;
  bool ready = false;
  int value = 0;

  std::thread worker([&] {
    std::unique_lock<std::mutex> lock(mutex);
    cv.wait(lock, [&] { return ready; });
    value = 7;
  });

  {
    std::lock_guard<std::mutex> lock(mutex);
    ready = true;
  }
  cv.notify_one();
  worker.join();
  std::cout << "value=" << value << '\n';
  return value == 7 ? 0 : 1;
}
