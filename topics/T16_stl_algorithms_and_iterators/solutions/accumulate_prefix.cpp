#include <iostream>
#include <numeric>
#include <vector>

int main() {
  const std::vector<int> samples{1, 2, 3, 4};
  const int total = std::accumulate(samples.begin(), samples.end(), 0);
  std::cout << "total=" << total << '\n';
  return total == 10 ? 0 : 1;
}
