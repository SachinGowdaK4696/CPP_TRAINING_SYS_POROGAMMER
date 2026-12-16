#include <array>
#include <cstdint>
#include <iostream>
#include <optional>

constexpr std::uint8_t kReadDataById = 0x22;
constexpr std::uint8_t kPositiveOffset = 0x40;
constexpr std::uint8_t kNegative = 0x7F;

struct UdsResponse {
  bool positive = false;
  std::uint8_t service = 0;
  std::uint16_t did = 0;
  std::uint8_t payload = 0;
};

std::optional<std::array<std::uint8_t, 3>> read_request(std::uint16_t did) {
  return std::array<std::uint8_t, 3>{
      kReadDataById, static_cast<std::uint8_t>(did >> 8u), static_cast<std::uint8_t>(did & 0xFFu)};
}

UdsResponse decode_response(const std::uint8_t* bytes, std::size_t length) {
  UdsResponse response;
  if (length >= 3 && bytes[0] == static_cast<std::uint8_t>(kReadDataById + kPositiveOffset)) {
    response.positive = true;
    response.service = kReadDataById;
    response.did = static_cast<std::uint16_t>((bytes[1] << 8u) | bytes[2]);
    if (length >= 4) {
      response.payload = bytes[3];
    }
    return response;
  }
  if (length >= 3 && bytes[0] == kNegative && bytes[1] == kReadDataById) {
    response.positive = false;
    response.service = kReadDataById;
    response.payload = bytes[2];
  }
  return response;
}

int main() {
  const auto request = read_request(0xF190);
  const std::uint8_t positive[] = {0x62, 0xF1, 0x90, 0x0A};
  const UdsResponse ok = decode_response(positive, sizeof positive);
  const std::uint8_t negative[] = {0x7F, 0x22, 0x31};
  const UdsResponse bad = decode_response(negative, sizeof negative);
  std::cout << "did=" << std::hex << ok.did << " nrc=" << static_cast<int>(bad.payload) << '\n';
  return (request && (*request)[0] == kReadDataById && ok.positive && ok.payload == 0x0A &&
          !bad.positive && bad.payload == 0x31)
             ? 0
             : 1;
}
