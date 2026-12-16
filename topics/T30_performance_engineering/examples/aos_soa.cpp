#include <chrono>
#include <cstdint>
#include <iostream>
#include <vector>

struct Sample {
  int value;
  int flags;
};

int main() {
  constexpr int kCount = 200000;
  std::vector<Sample> aos(static_cast<std::size_t>(kCount));
  std::vector<int> values(static_cast<std::size_t>(kCount));
  for (int i = 0; i < kCount; ++i) {
    aos[static_cast<std::size_t>(i)].value = i;
    values[static_cast<std::size_t>(i)] = i;
  }

  const auto start_aos = std::chrono::steady_clock::now();
  std::int64_t sum_aos = 0;
  for (const Sample& sample : aos) {
    sum_aos += sample.value;
  }
  const auto aos_us = std::chrono::duration_cast<std::chrono::microseconds>(
                          std::chrono::steady_clock::now() - start_aos)
                          .count();

  const auto start_soa = std::chrono::steady_clock::now();
  std::int64_t sum_soa = 0;
  for (int value : values) {
    sum_soa += value;
  }
  const auto soa_us = std::chrono::duration_cast<std::chrono::microseconds>(
                          std::chrono::steady_clock::now() - start_soa)
                          .count();

  std::cout << "sum=" << sum_aos << " aos_us=" << aos_us << " soa_us=" << soa_us << '\n';
  return (sum_aos == sum_soa && sum_aos > 0) ? 0 : 1;
}
