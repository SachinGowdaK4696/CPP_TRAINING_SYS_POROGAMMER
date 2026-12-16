#include <iostream>
#include <map>
#include <set>
#include <string>

int main() {
  std::map<int, std::string> speeds{{1, "slow"}, {3, "fast"}};
  speeds.emplace(2, "mid");
  const auto at = speeds.find(2);
  std::set<int> ids{3, 1, 2};
  std::cout << "mid=" << at->second << " begin=" << *ids.begin() << '\n';
  return (at != speeds.end() && at->second == "mid" && *ids.begin() == 1 && speeds.size() == 3)
             ? 0
             : 1;
}
