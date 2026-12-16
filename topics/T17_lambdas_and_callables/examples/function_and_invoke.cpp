#include <functional>
#include <iostream>

int twice(int value) { return value * 2; }

struct Adder {
  int base;
  int operator()(int value) const { return base + value; }
};

int main() {
  std::function<int(int)> call = twice;
  const int from_function = call(3);
  call = Adder{10};
  const int from_functor = std::invoke(call, 4);
  std::cout << "fn=" << from_function << " obj=" << from_functor << '\n';
  return (from_function == 6 && from_functor == 14) ? 0 : 1;
}
