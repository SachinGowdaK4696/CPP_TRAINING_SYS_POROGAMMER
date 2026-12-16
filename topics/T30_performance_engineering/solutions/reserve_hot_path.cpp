#include <cstdint>
#include <iostream>
#include <vector>

std::int64_t sum_reserved(const int* values, int count) {
  std::vector<int> kept;
  kept.reserve(static_cast<std::size_t>(count));
  for (int i = 0; i < count; ++i) {
    if ((values[i] & 1) == 0) {
      kept.push_back(values[i]);
    }
  }
  std::int64_t sum = 0;
  for (int value : kept) {
    sum += value;
  }
  return sum;
}

int main() {
  const int values[] = {1, 2, 3, 4};
  const std::int64_t sum = sum_reserved(values, 4);
  std::cout << "sum=" << sum << '\n';
  return sum == 6 ? 0 : 1;
}
