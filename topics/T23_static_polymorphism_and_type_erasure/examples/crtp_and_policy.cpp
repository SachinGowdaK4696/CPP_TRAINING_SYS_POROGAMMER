#include <iostream>

template <typename Derived>
struct Sensor {
  int read() const { return static_cast<const Derived*>(this)->read_impl(); }
};

struct Rail final : Sensor<Rail> {
  int read_impl() const { return 3300; }
};

struct Positive {
  static bool accept(int value) { return value > 0; }
};

template <typename Policy>
struct Gate {
  bool allow(int value) const { return Policy::accept(value); }
};

int main() {
  const Rail rail;
  const Gate<Positive> gate;
  std::cout << "rail=" << rail.read() << " allow=" << gate.allow(3) << '\n';
  return (rail.read() == 3300 && gate.allow(3) && !gate.allow(0)) ? 0 : 1;
}
