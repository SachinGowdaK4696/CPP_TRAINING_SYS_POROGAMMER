#pragma once

#include "pipeline/frame.hpp"

#include <cstddef>
#include <cstdint>

namespace pipeline {

constexpr std::uint32_t kWheelSpeedId = 0x123;

struct Decoded {
  bool ok = false;
  std::uint16_t raw = 0;
  std::uint8_t counter = 0;
};

inline std::uint8_t crc8(const std::uint8_t* data, std::size_t length) {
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

inline CanFrame make_speed_frame(std::uint16_t raw, std::uint8_t counter) {
  CanFrame frame;
  frame.id = kWheelSpeedId;
  frame.dlc = 8;
  frame.data[0] = static_cast<std::uint8_t>(raw & 0xFFu);
  frame.data[1] = static_cast<std::uint8_t>((raw >> 8u) & 0xFFu);
  frame.data[6] = counter;
  frame.data[7] = crc8(frame.data.data(), 7);
  return frame;
}

inline Decoded decode_wheel_speed(const CanFrame& frame) {
  Decoded decoded;
  if (frame.id != kWheelSpeedId || frame.dlc != 8) {
    return decoded;
  }
  if (crc8(frame.data.data(), 7) != frame.data[7]) {
    return decoded;
  }
  decoded.ok = true;
  decoded.raw = static_cast<std::uint16_t>(
      frame.data[0] | (static_cast<std::uint16_t>(frame.data[1]) << 8u));
  decoded.counter = frame.data[6];
  return decoded;
}

}  // namespace pipeline
