#include <chrono>
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
  constexpr int kCount = 40000;
  const auto start = std::chrono::steady_clock::now();
  std::int64_t sum = 0;
  for (int i = 0; i < kCount; ++i) {
    std::vector<int> sample{i};
    sum += sample[0];
  }
  const auto us = std::chrono::duration_cast<std::chrono::microseconds>(
                      std::chrono::steady_clock::now() - start)
                      .count();
  std::cout << "sum=" << sum << " us=" << us << '\n';
  return sum == static_cast<std::int64_t>(kCount) * (kCount - 1) / 2 ? 0 : 1;
}
