#include <iostream>
#include <vector>

int main() {
  std::vector<int> samples;
  samples.reserve(4);
  samples.push_back(10);
  const int* first = samples.data();
  samples.push_back(20);
  samples.emplace_back(30);
  const bool stable = samples.data() == first;
  std::cout << "size=" << samples.size() << " cap=" << samples.capacity()
            << " stable=" << stable << '\n';
  return (samples.size() == 3 && samples.capacity() >= 4 && stable && samples[2] == 30) ? 0 : 1;
}
