#include <iostream>

namespace {
constexpr int kLimit = 3;

int bump_static() {
  static int calls = 0;
  return ++calls;
}
}  // namespace

int sum_prefix(const int* values, int count) {
  int total = 0;
  for (int i = 0; i < count; ++i) {
    total += values[i];
  }
  return total;
}

int main() {
  int readings[kLimit] = {2, 4, 6};
  const int total = sum_prefix(readings, kLimit);
  const int first = bump_static();
  const int second = bump_static();
  std::cout << "total=" << total << " calls=" << first << ',' << second << '\n';
  return (total == 12 && first == 1 && second == 2) ? 0 : 1;
}
