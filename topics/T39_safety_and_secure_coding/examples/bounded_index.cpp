#include <cstddef>
#include <iostream>

enum class Mode { Off, Running };

bool in_range(std::size_t index, std::size_t length) { return index < length; }

int main() {
  const int samples[] = {3, 5, 8};
  const std::size_t index = 2;
  if (!in_range(index, 3)) {
    return 1;
  }
  const Mode mode = Mode::Running;
  const int value = samples[index];
  std::cout << "value=" << value << " running=" << (mode == Mode::Running) << '\n';
  return (value == 8 && mode == Mode::Running) ? 0 : 1;
}
