#include <iostream>

class IntPool {
 public:
  static constexpr int kSlots = 4;

  int* acquire() {
    for (Slot& slot : slots_) {
      if (!slot.used) {
        slot.used = true;
        slot.value = 0;
        return &slot.value;
      }
    }
    return nullptr;
  }

  void release(int* value) {
    for (Slot& slot : slots_) {
      if (&slot.value == value) {
        slot.used = false;
        return;
      }
    }
  }

 private:
  struct Slot {
    bool used = false;
    int value = 0;
  };
  Slot slots_[kSlots]{};
};

int main() {
  IntPool pool;
  int* first = pool.acquire();
  int* second = pool.acquire();
  if (first == nullptr || second == nullptr) {
    return 1;
  }
  *first = 10;
  *second = 20;
  pool.release(first);
  int* reused = pool.acquire();
  std::cout << "reused=" << (reused == first) << " second=" << *second << '\n';
  return (reused == first && *second == 20) ? 0 : 1;
}
