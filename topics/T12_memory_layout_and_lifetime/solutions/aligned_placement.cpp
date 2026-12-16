#include <cstddef>
#include <iostream>
#include <new>

struct Sample {
  int value;
  explicit Sample(int v) : value(v) {}
};

int main() {
  alignas(Sample) unsigned char storage[sizeof(Sample)];
  auto* sample = new (storage) Sample{11};
  const int value = sample->value;
  sample->~Sample();
  std::cout << "value=" << value << '\n';
  return value == 11 ? 0 : 1;
}
