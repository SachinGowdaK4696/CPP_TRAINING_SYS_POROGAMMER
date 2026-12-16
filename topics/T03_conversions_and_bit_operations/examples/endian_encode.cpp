#include <cstdint>
#include <iostream>

void store_le_u16(std::uint8_t out[2], std::uint16_t value) {
  out[0] = static_cast<std::uint8_t>(value & 0xFFu);
  out[1] = static_cast<std::uint8_t>((value >> 8) & 0xFFu);
}

std::uint16_t load_le_u16(const std::uint8_t in[2]) {
  return static_cast<std::uint16_t>(in[0] | (static_cast<std::uint16_t>(in[1]) << 8));
}

const char* host_endian() {
  const std::uint16_t probe = 0x0102;
  const auto* bytes = reinterpret_cast<const std::uint8_t*>(&probe);
  return bytes[0] == 0x02 ? "little" : "big";
}

int main() {
  std::uint8_t wire[2] = {};
  store_le_u16(wire, 0x1234);
  const std::uint16_t back = load_le_u16(wire);
  std::cout << "wire=" << static_cast<int>(wire[0]) << ',' << static_cast<int>(wire[1])
            << " host=" << host_endian() << '\n';
  return (wire[0] == 0x34 && wire[1] == 0x12 && back == 0x1234) ? 0 : 1;
}
