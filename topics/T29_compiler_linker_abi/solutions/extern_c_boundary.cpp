#include <iostream>

extern "C" {
int read_status() { return 3; }
}

int main() {
  std::cout << "status=" << read_status() << '\n';
  return read_status() == 3 ? 0 : 1;
}
