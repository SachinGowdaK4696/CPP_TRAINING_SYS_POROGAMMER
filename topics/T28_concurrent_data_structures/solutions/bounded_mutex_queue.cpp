#include <iostream>
#include <mutex>
#include <utility>

class BoundedQueue {
 public:
  static constexpr int kCapacity = 4;

  bool try_push(int value) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (size_ == kCapacity) {
      ++dropped_;
      return false;
    }
    slots_[tail_] = value;
    tail_ = (tail_ + 1) % kCapacity;
    ++size_;
    return true;
  }

  bool try_pop(int& out) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (size_ == 0) {
      return false;
    }
    out = slots_[head_];
    head_ = (head_ + 1) % kCapacity;
    --size_;
    return true;
  }

  int dropped() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return dropped_;
  }

 private:
  mutable std::mutex mutex_;
  int slots_[kCapacity] = {};
  int head_ = 0;
  int tail_ = 0;
  int size_ = 0;
  int dropped_ = 0;
};

int main() {
  BoundedQueue queue;
  for (int value = 0; value < 6; ++value) {
    queue.try_push(value);
  }
  int first = -1;
  const bool popped = queue.try_pop(first);
  std::cout << "first=" << first << " dropped=" << queue.dropped() << '\n';
  return (popped && first == 0 && queue.dropped() == 2) ? 0 : 1;
}
