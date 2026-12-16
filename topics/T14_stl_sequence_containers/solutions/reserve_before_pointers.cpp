#include <iostream>
#include <vector>

int main() {
  std::vector<int> values;
  values.reserve(8);
  values.push_back(1);
  int* first = values.data();
  values.push_back(2);
  values.push_back(3);
  const int via_pointer = *first;
  std::cout << "first=" << via_pointer << " size=" << values.size() << '\n';
  return (via_pointer == 1 && values.size() == 3) ? 0 : 1;
}
