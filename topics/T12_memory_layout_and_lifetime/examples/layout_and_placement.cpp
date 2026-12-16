#include <cstddef>
#include <cstdint>
#include <iostream>
#include <new>
#include <type_traits>

struct Frame {
  std::uint8_t id;
  std::uint32_t ticks;
  std::uint8_t flags;
};

struct Sample {
  int value;
  explicit Sample(int v) : value(v) {}
  ~Sample() = default;
};

int main() {
  static_assert(std::is_trivially_copyable<Frame>::value, "Frame is a byte blob");
  static_assert(sizeof(Frame) > 6, "padding is expected between id and ticks");

  alignas(Sample) unsigned char storage[sizeof(Sample)];
  Sample* sample = new (storage) Sample{42};
  const int value = sample->value;
  sample->~Sample();

  std::cout << "sizeof=" << sizeof(Frame) << " align=" << alignof(Frame)
            << " value=" << value << '\n';
  return value == 42 ? 0 : 1;
}
