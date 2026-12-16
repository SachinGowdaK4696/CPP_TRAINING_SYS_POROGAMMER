#include <iostream>
#include <string>
#include <type_traits>
#include <variant>

int main() {
  std::variant<int, std::string> reading{std::string("3.3")};
  const std::string text = std::visit(
      [](const auto& value) -> std::string {
        if constexpr (std::is_same_v<std::decay_t<decltype(value)>, int>) {
          return std::to_string(value);
        } else {
          return value;
        }
      },
      reading);
  std::cout << "text=" << text << '\n';
  return text == "3.3" ? 0 : 1;
}
