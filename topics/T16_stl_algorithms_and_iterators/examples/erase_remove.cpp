#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  std::vector<int> samples{1, 2, 3, 2, 4};
  samples.erase(std::remove(samples.begin(), samples.end(), 2), samples.end());
  const bool no_twos = std::find(samples.begin(), samples.end(), 2) == samples.end();
  std::cout << "size=" << samples.size() << '\n';
  return (no_twos && samples.size() == 3 && samples[0] == 1 && samples[2] == 4) ? 0 : 1;
}
