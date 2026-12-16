#include <iostream>
#include <type_traits>

template <typename T>
std::enable_if_t<std::is_integral_v<T>, T> double_it(T value) {
  return static_cast<T>(value * 2);
}

int main() {
  const int doubled = double_it(21);
  std::cout << "doubled=" << doubled << '\n';
  return doubled == 42 ? 0 : 1;
}
