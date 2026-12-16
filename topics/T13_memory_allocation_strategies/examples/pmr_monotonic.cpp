#include <iostream>
#include <memory_resource>
#include <vector>

int main() {
  unsigned char buffer[256];
  std::pmr::monotonic_buffer_resource arena(buffer, sizeof buffer);
  std::pmr::vector<int> values(&arena);
  values.push_back(1);
  values.push_back(2);
  values.push_back(3);
  const int last = values.back();
  std::cout << "size=" << values.size() << " last=" << last << '\n';
  return (values.size() == 3 && last == 3) ? 0 : 1;
}
