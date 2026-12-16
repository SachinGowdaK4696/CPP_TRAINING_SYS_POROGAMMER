#include "clamp.hpp"

#include <iostream>

int main() {
  const int low = clamp_to_nonnegative(-4);
  const int high = clamp_to_nonnegative(4);
  std::cout << "low=" << low << " high=" << high << '\n';
  return (low == 0 && high == 4) ? 0 : 1;
}
