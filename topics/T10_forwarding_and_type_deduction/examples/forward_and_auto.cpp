#include <iostream>
#include <string>
#include <utility>

void sink(const std::string& value) { std::cout << "lvalue " << value << '\n'; }

void sink(std::string&& value) { std::cout << "rvalue " << value << '\n'; }

template <typename T>
void publish(T&& value) {
  sink(std::forward<T>(value));
}

const int& source_of(const int& value) { return value; }

template <typename T>
decltype(auto) passthrough(T&& value) {
  return std::forward<T>(value);
}

int main() {
  std::string name = "adc";
  publish(name);
  publish(std::string("temp"));

  decltype(auto) alias = passthrough(name);
  alias += "0";

  const int reading = 5;
  auto copied = source_of(reading);
  decltype(auto) same = source_of(reading);
  copied += 1;

  std::cout << "name=" << name << " copied=" << copied << " same=" << same << '\n';
  return (name == "adc0" && copied == 6 && same == 5) ? 0 : 1;
}
