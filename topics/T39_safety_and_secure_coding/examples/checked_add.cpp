#include <cstdint>
#include <iostream>
#include <limits>

bool checked_add(int left, int right, int& out) {
  if ((right > 0 && left > std::numeric_limits<int>::max() - right) ||
      (right < 0 && left < std::numeric_limits<int>::min() - right)) {
    return false;
  }
  out = left + right;
  return true;
}

int main() {
  int sum = 0;
  const bool ok = checked_add(20, 22, sum);
  int overflow = 0;
  const bool rejected = !checked_add(std::numeric_limits<int>::max(), 1, overflow);
  std::cout << "sum=" << sum << " rejected=" << rejected << '\n';
  return (ok && sum == 42 && rejected) ? 0 : 1;
}
