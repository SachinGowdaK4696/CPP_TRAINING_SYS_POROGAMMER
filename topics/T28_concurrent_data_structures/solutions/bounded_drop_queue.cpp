#include <cstddef>
#include <iostream>
#include <mutex>
#include <utility>

template <typename T, std::size_t Capacity>
class DropQueue {
  static_assert(Capacity > 0, "capacity");

 public:
  bool push(T value) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (size_ == Capacity) {
      ++dropped_;
      return false;
    }
    slots_[tail_] = std::move(value);
    tail_ = (tail_ + 1) % Capacity;
    ++size_;
    return true;
  }

  bool pop(T& out) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (size_ == 0) {
      return false;
    }
    out = std::move(slots_[head_]);
    head_ = (head_ + 1) % Capacity;
    --size_;
    return true;
  }

  int dropped() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return dropped_;
  }

 private:
  T slots_[Capacity]{};
  std::size_t head_ = 0;
  std::size_t tail_ = 0;
  std::size_t size_ = 0;
  int dropped_ = 0;
  mutable std::mutex mutex_;
};

int main() {
  DropQueue<int, 2> queue;
  const bool first = queue.push(1);
  const bool second = queue.push(2);
  const bool third = queue.push(3);
  int value = 0;
  const bool popped = queue.pop(value);
  std::cout << "value=" << value << " dropped=" << queue.dropped() << '\n';
  return (first && second && !third && popped && value == 1 && queue.dropped() == 1) ? 0 : 1;
}
