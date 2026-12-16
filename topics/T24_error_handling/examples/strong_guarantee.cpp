#include <iostream>
#include <utility>
#include <vector>

void append_pair(std::vector<int>& values, int value) {
  std::vector<int> updated = values;
  updated.push_back(value);
  updated.push_back(value);
  values.swap(updated);
}

int main() {
  std::vector<int> values{1};
  append_pair(values, 5);
  std::cout << "size=" << values.size() << " last=" << values.back() << '\n';
  return (values.size() == 3 && values[0] == 1 && values[2] == 5) ? 0 : 1;
}
