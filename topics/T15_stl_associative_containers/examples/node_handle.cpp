#include <iostream>
#include <map>
#include <string>
#include <utility>

int main() {
  std::map<int, std::string> table{{10, "adc"}};
  auto node = table.extract(10);
  node.key() = 11;
  table.insert(std::move(node));
  const bool moved = table.find(10) == table.end() && table.at(11) == "adc";
  std::cout << "moved=" << moved << '\n';
  return moved ? 0 : 1;
}
