#include <iostream>

[[nodiscard]] int parse_id(const char* text) {
  return text[0] == 'a' ? 1 : 0;
}

int main() {
  int id = 0;
  if (int parsed = parse_id("adc"); parsed > 0) {
    id = parsed;
  }
  std::cout << "id=" << id << '\n';
  return id == 1 ? 0 : 1;
}
