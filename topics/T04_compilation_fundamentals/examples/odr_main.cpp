#include "version.hpp"

#include <iostream>

int main() {
  const int result = add_offset(1) + scale(2);
  std::cout << "result=" << result << " version=" << api_version() << '\n';
  return result == 13 ? 0 : 1;
}
