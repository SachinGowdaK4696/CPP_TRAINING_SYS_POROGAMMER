#include <cstddef>
#include <iostream>

int sum_decayed(const int* first, std::size_t count) {
  int total = 0;
  for (std::size_t i = 0; i < count; ++i) {
    total += first[i];
  }
  return total;
}

void fill_offset(int* begin, int* end, int value) {
  for (int* p = begin; p != end; ++p) {
    *p = value + static_cast<int>(p - begin);
  }
}

int main() {
  int samples[4] = {};
  fill_offset(samples, samples + 4, 10);
  const int total = sum_decayed(samples, 4);
  const int* const stable = &samples[1];
  std::cout << "total=" << total << " mid=" << *stable << '\n';
  return (total == 46 && *stable == 11) ? 0 : 1;
}
