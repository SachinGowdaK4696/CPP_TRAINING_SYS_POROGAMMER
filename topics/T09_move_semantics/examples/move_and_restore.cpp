#include <iostream>
#include <string>
#include <utility>

int main() {
  std::string source = "rail";
  std::string destination = std::move(source);
  source = "restored";
  std::cout << "destination=" << destination << " source=" << source << '\n';
  return (destination == "rail" && source == "restored") ? 0 : 1;
}
