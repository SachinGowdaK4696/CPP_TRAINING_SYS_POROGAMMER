#include <iostream>
#include <utility>

struct Immobile {
  int value;
  explicit Immobile(int v) : value(v) {}
  Immobile(const Immobile&) = delete;
  Immobile& operator=(const Immobile&) = delete;
  Immobile(Immobile&&) = delete;
  Immobile& operator=(Immobile&&) = delete;
};

Immobile make() { return Immobile{7}; }

int main() {
  Immobile object = make();
  std::cout << "value=" << object.value << '\n';
  return object.value == 7 ? 0 : 1;
}
