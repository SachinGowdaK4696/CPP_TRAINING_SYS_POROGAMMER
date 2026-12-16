#include <array>
#include <cstddef>
#include <iostream>

template <typename T, std::size_t N>
struct Ring {
  std::array<T, N> slots{};
  std::size_t count = 0;

  bool push(const T& value) {
    if (count == N) {
      return false;
    }
    slots[count] = value;
    ++count;
    return true;
  }
};

template <std::size_t N>
using IntRing = Ring<int, N>;

int main() {
  IntRing<2> ring;
  const bool first = ring.push(1);
  const bool second = ring.push(2);
  const bool third = ring.push(3);
  std::cout << "count=" << ring.count << '\n';
  return (first && second && !third && ring.slots[1] == 2) ? 0 : 1;
}
