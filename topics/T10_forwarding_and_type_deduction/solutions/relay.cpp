#include <iostream>
#include <string>
#include <utility>

void sink(const std::string& value) { std::cout << "copy-or-lvalue " << value << '\n'; }

void sink(std::string&& value) { std::cout << "move " << value << '\n'; }

template <typename T>
void relay(T&& value) {
  sink(std::forward<T>(value));
}

int main() {
  std::string kept = "kept";
  relay(kept);
  relay(std::string("temp"));
  std::cout << "kept=" << kept << '\n';
  return kept == "kept" ? 0 : 1;
}
