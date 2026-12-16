#include <iostream>
#include <system_error>

std::error_code load_scale(int raw, int& scale) {
  if (raw <= 0) {
    scale = 0;
    return std::make_error_code(std::errc::invalid_argument);
  }
  scale = raw;
  return {};
}

int main() {
  int scale = -1;
  const std::error_code bad = load_scale(0, scale);
  const std::error_code ok = load_scale(4, scale);
  std::cout << "bad=" << bad.value() << " scale=" << scale << '\n';
  return (bad == std::errc::invalid_argument && !ok && scale == 4) ? 0 : 1;
}
