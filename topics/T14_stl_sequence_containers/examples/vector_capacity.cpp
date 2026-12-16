#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<std::string> names;
  names.reserve(4);
  const std::size_t capacity = names.capacity();
  names.emplace_back("adc");
  names.emplace_back("can");
  const bool stable = names.capacity() == capacity;
  std::cout << "size=" << names.size() << " capacity=" << names.capacity() << '\n';
  return (stable && names.size() == 2 && names[1] == "can") ? 0 : 1;
}
