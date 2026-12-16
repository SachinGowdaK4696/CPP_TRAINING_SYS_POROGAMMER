#include <cstddef>
#include <iostream>

class BoundedLog {
 public:
  static constexpr std::size_t kCapacity = 4;

  bool push(int value) {
    if (size_ == kCapacity) {
      ++dropped_;
      return false;
    }
    entries_[size_] = value;
    ++size_;
    return true;
  }

  std::size_t size() const { return size_; }
  int dropped() const { return dropped_; }
  int at(std::size_t index) const { return entries_[index]; }

 private:
  int entries_[kCapacity] = {};
  std::size_t size_ = 0;
  int dropped_ = 0;
};

int main() {
  BoundedLog log;
  for (int value = 0; value < 6; ++value) {
    log.push(value);
  }
  std::cout << "size=" << log.size() << " dropped=" << log.dropped() << '\n';
  return (log.size() == 4 && log.dropped() == 2 && log.at(3) == 3) ? 0 : 1;
}
