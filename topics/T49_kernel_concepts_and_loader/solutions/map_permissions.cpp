#include <iostream>
#include <sstream>
#include <string>

bool executable_mapping(const std::string& line) {
  std::istringstream fields(line);
  std::string range;
  std::string perms;
  if (!(fields >> range >> perms)) {
    return false;
  }
  return perms.find('r') != std::string::npos && perms.find('x') != std::string::npos;
}

int main() {
  const bool code = executable_mapping("55aa-55bb r-xp 00000000 08:01 1 /tmp/app");
  const bool path_decoy = executable_mapping("55cc-55dd r--p 00000000 08:01 2 /opt/export/libx.so");
  std::cout << "code=" << code << " decoy=" << path_decoy << '\n';
  return (code && !path_decoy) ? 0 : 1;
}
