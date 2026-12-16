#include <iostream>

class Millivolts {
 public:
  explicit Millivolts(int value) : value_(value) {}
  Millivolts() : Millivolts(0) {}
  int get() const { return value_; }

 private:
  int value_;
};

int main() {
  const Millivolts unnamed;
  const Millivolts rail(3300);
  std::cout << "unnamed=" << unnamed.get() << " rail=" << rail.get() << '\n';
  return (unnamed.get() == 0 && rail.get() == 3300) ? 0 : 1;
}
