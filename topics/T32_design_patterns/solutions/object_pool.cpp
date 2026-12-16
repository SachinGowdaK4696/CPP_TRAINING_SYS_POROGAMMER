#include <iostream>
#include <optional>

class SlotPool {
 public:
  std::optional<int> acquire() {
    for (int i = 0; i < kSlots; ++i) {
      if (!used_[i]) {
        used_[i] = true;
        return i;
      }
    }
    return std::nullopt;
  }

  void release(int slot) { used_[slot] = false; }

 private:
  static constexpr int kSlots = 2;
  bool used_[kSlots] = {};
};

int main() {
  SlotPool pool;
  const std::optional<int> first = pool.acquire();
  const std::optional<int> second = pool.acquire();
  const std::optional<int> third = pool.acquire();
  pool.release(*first);
  const std::optional<int> reused = pool.acquire();
  std::cout << "reused=" << *reused << " third=" << third.has_value() << '\n';
  return (first && second && !third && reused && *reused == *first) ? 0 : 1;
}
