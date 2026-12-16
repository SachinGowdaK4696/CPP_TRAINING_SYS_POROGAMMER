#include <iostream>

namespace {
int local_bias() { return 3; }
}

constexpr int square(int value) { return value * value; }

int main() {
  const int area = square(4);
  const int adjusted = area + local_bias();
  std::cout << "adjusted=" << adjusted << '\n';
  return adjusted == 19 ? 0 : 1;
}
