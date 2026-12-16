#include <atomic>
#include <iostream>

int main() {
  std::atomic<int> value{0};
  int expected = 0;
  const bool swapped = value.compare_exchange_strong(
      expected, 1, std::memory_order_acq_rel, std::memory_order_acquire);
  expected = 0;
  const bool rejected = !value.compare_exchange_strong(
      expected, 2, std::memory_order_acq_rel, std::memory_order_acquire);
  std::cout << "value=" << value.load(std::memory_order_acquire) << " expected=" << expected
            << '\n';
  return (swapped && rejected && value.load() == 1 && expected == 1) ? 0 : 1;
}
