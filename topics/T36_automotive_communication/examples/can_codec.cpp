#include <array>
#include <cstdint>
#include <cstring>
#include <iostream>

struct CanFrame {
  std::uint32_t id = 0;
  std::uint8_t dlc = 0;
  std::array<std::uint8_t, 8> data{};
};

constexpr std::uint32_t kWheelSpeedId = 0x123;
constexpr double kSpeedScale = 0.01;

std::uint8_t crc8(const std::uint8_t* data, std::size_t length) {
  std::uint8_t crc = 0;
  for (std::size_t i = 0; i < length; ++i) {
    crc = static_cast<std::uint8_t>(crc ^ data[i]);
    for (int bit = 0; bit < 8; ++bit) {
      if ((crc & 0x80u) != 0u) {
        crc = static_cast<std::uint8_t>(static_cast<std::uint8_t>(crc << 1u) ^ 0x07u);
      } else {
        crc = static_cast<std::uint8_t>(crc << 1u);
      }
    }
  }
  return crc;
}

CanFrame encode_speed(std::uint16_t raw, std::uint8_t counter) {
  CanFrame frame;
  frame.id = kWheelSpeedId;
  frame.dlc = 8;
  frame.data[0] = static_cast<std::uint8_t>(raw & 0xFFu);
  frame.data[1] = static_cast<std::uint8_t>((raw >> 8u) & 0xFFu);
  frame.data[6] = counter;
  frame.data[7] = crc8(frame.data.data(), 7);
  return frame;
}

bool decode_speed(const CanFrame& frame, double& speed, std::uint8_t& counter) {
  if (frame.id != kWheelSpeedId || frame.dlc != 8) {
    return false;
  }
  if (crc8(frame.data.data(), 7) != frame.data[7]) {
    return false;
  }
  const std::uint16_t raw = static_cast<std::uint16_t>(
      frame.data[0] | (static_cast<std::uint16_t>(frame.data[1]) << 8u));
  speed = static_cast<double>(raw) * kSpeedScale;
  counter = frame.data[6];
  return true;
}

#if defined(__linux__) && __has_include(<linux/can.h>)
#include <linux/can.h>
bool socketcan_layout_matches(const CanFrame& frame) {
  can_frame out{};
  out.can_id = frame.id;
  out.can_dlc = frame.dlc;
  std::memcpy(out.data, frame.data.data(), frame.dlc);
  return out.can_id == frame.id && out.can_dlc == frame.dlc && out.data[0] == frame.data[0];
}
#else
bool socketcan_layout_matches(const CanFrame&) { return true; }
#endif

int main() {
  const CanFrame frame = encode_speed(12345, 4);
  double speed = 0;
  std::uint8_t counter = 0;
  const bool ok = decode_speed(frame, speed, counter);
  CanFrame bad = frame;
  bad.dlc = 4;
  double ignored = 0;
  std::uint8_t ignored_counter = 0;
  const bool rejected = !decode_speed(bad, ignored, ignored_counter);
  std::cout << "speed=" << speed << " counter=" << static_cast<int>(counter) << '\n';
  return (ok && rejected && counter == 4 && speed > 123.44 && speed < 123.46 &&
          socketcan_layout_matches(frame))
             ? 0
             : 1;
}
