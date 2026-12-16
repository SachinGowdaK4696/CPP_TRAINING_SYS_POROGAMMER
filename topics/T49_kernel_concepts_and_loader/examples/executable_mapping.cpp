#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

int main() {
  std::ifstream maps("/proc/self/maps");
  if (!maps) {
    return 1;
  }
  std::string line;
  while (std::getline(maps, line)) {
    std::istringstream fields(line);
    std::string range;
    std::string perms;
    if (!(fields >> range >> perms)) {
      continue;
    }
    if (perms.find('r') != std::string::npos && perms.find('x') != std::string::npos) {
      std::cout << perms << ' ' << range << '\n';
      return 0;
    }
  }
  return 1;
}
