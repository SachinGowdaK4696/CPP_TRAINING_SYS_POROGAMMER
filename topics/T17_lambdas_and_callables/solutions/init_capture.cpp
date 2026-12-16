#include <iostream>
#include <string>
#include <utility>

int main() {
  std::string name = "adc";
  auto reader = [owned = std::move(name)]() { return owned; };
  const std::string value = reader();
  std::cout << "value=" << value << " source_size=" << name.size() << '\n';
  return (value == "adc" && name.empty()) ? 0 : 1;
}
