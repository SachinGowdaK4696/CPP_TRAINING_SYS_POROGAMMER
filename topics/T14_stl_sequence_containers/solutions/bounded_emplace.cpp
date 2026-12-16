#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

struct Reading {
  int id;
  int value;
};

std::vector<Reading> collect(const int* values, std::size_t count) {
  std::vector<Reading> out;
  out.reserve(count);
  for (std::size_t i = 0; i < count; ++i) {
    out.emplace_back(Reading{static_cast<int>(i), values[i]});
  }
  return out;
}

int main() {
  const int values[] = {5, 6, 7};
  const std::vector<Reading> readings = collect(values, 3);
  std::cout << "n=" << readings.size() << " last=" << readings.back().value << '\n';
  return (readings.size() == 3 && readings.back().id == 2 && readings.back().value == 7) ? 0 : 1;
}
