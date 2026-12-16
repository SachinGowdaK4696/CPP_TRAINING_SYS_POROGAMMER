#include <iostream>

int main() {
  int base = 10;
  auto add = [base](int value) { return base + value; };
  base = 0;
  const int with_copy = add(5);

  int scale = 2;
  auto times = [&scale](int value) { return value * scale; };
  scale = 3;
  const int with_ref = times(4);

  auto generic = [](auto a, auto b) { return a + b; };
  std::cout << "copy=" << with_copy << " ref=" << with_ref
            << " generic=" << generic(1, 2) << '\n';
  return (with_copy == 15 && with_ref == 12 && generic(1, 2) == 3) ? 0 : 1;
}
