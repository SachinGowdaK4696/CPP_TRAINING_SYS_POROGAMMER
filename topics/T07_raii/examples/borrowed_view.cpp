#include <iostream>
#include <string_view>

std::string_view first_word(std::string_view line) {
  const auto end = line.find(' ');
  return line.substr(0, end);
}

int main() {
  const char buffer[] = "rail 3300";
  const std::string_view word = first_word(buffer);
  std::cout << word << '\n';
  return word == "rail" ? 0 : 1;
}
