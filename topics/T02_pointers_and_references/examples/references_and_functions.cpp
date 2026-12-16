#include <iostream>

int apply(int value, int (*op)(int)) {
  return op(value);
}

int twice(int v) { return v * 2; }

void increment(int& target) { ++target; }

int main() {
  int reading = 21;
  increment(reading);
  const int scaled = apply(reading, &twice);
  int* maybe = nullptr;
  const bool absent = (maybe == nullptr);
  std::cout << "scaled=" << scaled << " absent=" << absent << '\n';
  return (scaled == 44 && absent) ? 0 : 1;
}
