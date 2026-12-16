#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct Sample {
  std::string name;
  std::vector<int> values;
};

int main() {
  Sample original{"rail", {1, 2, 3}};
  Sample copy = original;
  copy.values.push_back(4);
  Sample moved = std::move(original);
  moved.name += "!";
  std::cout << "copy=" << copy.values.size() << " moved=" << moved.name << '\n';
  return (copy.values.size() == 4 && moved.name == "rail!") ? 0 : 1;
}
