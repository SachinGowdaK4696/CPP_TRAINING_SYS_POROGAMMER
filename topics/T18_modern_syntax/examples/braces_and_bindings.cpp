#include <iostream>
#include <string>
#include <utility>

struct Sample {
  int id;
  int value;
};

int main() {
  Sample sample{7, 3300};
  auto [id, value] = sample;
  std::pair<int, std::string> named{id, "rail"};
  std::cout << "id=" << id << " value=" << value << " name=" << named.second << '\n';
  return (id == 7 && value == 3300 && named.second == "rail") ? 0 : 1;
}
