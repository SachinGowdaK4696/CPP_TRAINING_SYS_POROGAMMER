#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
  std::vector<int> samples{4, 1, 3, 2};
  std::sort(samples.begin(), samples.end());
  const auto found = std::lower_bound(samples.begin(), samples.end(), 3);
  std::vector<int> doubled(samples.size());
  std::transform(samples.begin(), samples.end(), doubled.begin(),
                 [](int value) { return value * 2; });
  std::cout << "found=" << *found << " last=" << doubled.back() << '\n';
  return (std::is_sorted(samples.begin(), samples.end()) && *found == 3 && doubled.back() == 8)
             ? 0
             : 1;
}
