#include <array>
#include <iostream>

struct Record {
  int severity = 0;
};

class BoundedLog {
 public:
  bool submit(Record record) {
    if (size_ == slots_.size()) {
      ++dropped_;
      return false;
    }
    slots_[size_] = record;
    ++size_;
    return true;
  }
  int dropped() const { return dropped_; }
  int size() const { return static_cast<int>(size_); }

 private:
  std::array<Record, 2> slots_{};
  std::size_t size_ = 0;
  int dropped_ = 0;
};

int main() {
  BoundedLog log;
  int accepted = 0;
  for (int i = 0; i < 3; ++i) {
    if (log.submit(Record{i})) {
      ++accepted;
    }
  }
  std::cout << "accepted=" << accepted << " dropped=" << log.dropped() << '\n';
  return (accepted == 2 && log.dropped() == 1 && log.size() == 2) ? 0 : 1;
}
