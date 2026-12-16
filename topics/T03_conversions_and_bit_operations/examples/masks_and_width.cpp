#include <cstdint>
#include <iostream>

constexpr std::uint8_t kReady = 0x01;
constexpr std::uint8_t kError = 0x02;
constexpr std::uint8_t kModeShift = 4;
constexpr std::uint8_t kModeMask = 0x07;

std::uint8_t pack(bool ready, bool error, std::uint8_t mode) {
  std::uint8_t bits = 0;
  if (ready) {
    bits = static_cast<std::uint8_t>(bits | kReady);
  }
  if (error) {
    bits = static_cast<std::uint8_t>(bits | kError);
  }
  bits = static_cast<std::uint8_t>(bits | ((mode & kModeMask) << kModeShift));
  return bits;
}

int main() {
  const std::uint8_t bits = pack(true, false, 0x5);
  const bool ready = (bits & kReady) != 0;
  const std::uint8_t mode = static_cast<std::uint8_t>((bits >> kModeShift) & kModeMask);
  std::cout << "bits=" << static_cast<int>(bits) << " mode=" << static_cast<int>(mode) << '\n';
  return (ready && mode == 0x5 && bits == 0x51) ? 0 : 1;
}
