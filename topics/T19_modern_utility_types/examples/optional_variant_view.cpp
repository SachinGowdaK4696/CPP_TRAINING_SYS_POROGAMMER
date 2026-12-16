#include <iostream>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

std::optional<int> parse_port(std::string_view text) {
  if (text == "ephemeral") {
    return std::nullopt;
  }
  return 8080;
}

int main() {
  const std::optional<int> missing = parse_port("ephemeral");
  const std::optional<int> present = parse_port("fixed");
  std::variant<int, std::string> body{std::string("ok")};
  const std::string_view label = "rail";
  std::cout << "missing=" << missing.has_value() << " port=" << *present
            << " alt=" << std::get<std::string>(body) << " label=" << label << '\n';
  return (!missing && present && *present == 8080 && label == "rail") ? 0 : 1;
}
