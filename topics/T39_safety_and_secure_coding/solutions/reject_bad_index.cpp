#include <cstddef>
#include <iostream>
#include <optional>

std::optional<int> at(const int* samples, std::size_t length, std::size_t index) {
  if (samples == nullptr || index >= length) {
    return std::nullopt;
  }
  return samples[index];
}

int main() {
  const int samples[] = {4, 5, 6};
  const std::optional<int> value = at(samples, 3, 1);
  const std::optional<int> missing = at(samples, 3, 3);
  const std::optional<int> null_input = at(nullptr, 3, 0);
  std::cout << "value=" << *value << '\n';
  return (value && *value == 5 && !missing && !null_input) ? 0 : 1;
}
