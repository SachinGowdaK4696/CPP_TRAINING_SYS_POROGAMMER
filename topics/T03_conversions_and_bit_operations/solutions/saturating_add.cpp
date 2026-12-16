#include <cstdint>
#include <iostream>
#include <limits>

bool saturating_add(std::uint16_t a, std::uint16_t b, std::uint16_t& out) {
  const std::uint32_t sum = static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b);
  if (sum > std::numeric_limits<std::uint16_t>::max()) {
    out = std::numeric_limits<std::uint16_t>::max();
    return false;
  }
  out = static_cast<std::uint16_t>(sum);
  return true;
}

int main() {
  std::uint16_t ok = 0;
  std::uint16_t capped = 0;
  const bool fit = saturating_add(1000, 2000, ok);
  const bool overflowed = !saturating_add(60000, 60000, capped);
  std::cout << "ok=" << ok << " capped=" << capped << '\n';
  return (fit && ok == 3000 && overflowed && capped == 65535) ? 0 : 1;
}
