#include <iostream>
#include <mutex>

class Counter {
 public:
  void add(int delta) {
    std::lock_guard<std::mutex> lock(mutex_);
    value_ += delta;
  }
  int get() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return value_;
  }

 private:
  mutable std::mutex mutex_;
  int value_ = 0;
};

int main() {
  Counter counter;
  counter.add(4);
  counter.add(5);
  const int value = counter.get();
  std::cout << "value=" << value << '\n';
  return value == 9 ? 0 : 1;
}
