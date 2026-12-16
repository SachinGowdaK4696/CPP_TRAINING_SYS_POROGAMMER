#include "sample/window.hpp"

#include <iostream>

int main() {
  const int sum = window_sum(20, 22);
  const int clamped = clamp_to(sum, 40);
  std::cout << "sum=" << sum << " clamped=" << clamped << '\n';
  return (sum == 42 && clamped == 40) ? 0 : 1;
}
