#include <iostream>
#include <string>

std::string make_name() { return "rail"; }

int main() {
  const std::string& extended = make_name();
  const std::string owner = extended;
  std::cout << "name=" << owner << '\n';
  return owner == "rail" ? 0 : 1;
}
