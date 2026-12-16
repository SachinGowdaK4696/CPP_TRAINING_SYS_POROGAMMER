#include "pipeline/decoder.hpp"

#include <gtest/gtest.h>

TEST(Decoder, AcceptsAGoodSpeedFrame) {
  const pipeline::CanFrame frame = pipeline::make_speed_frame(12345, 4);
  const pipeline::Decoded decoded = pipeline::decode_wheel_speed(frame);
  EXPECT_TRUE(decoded.ok);
  EXPECT_EQ(decoded.raw, 12345);
  EXPECT_EQ(decoded.counter, 4);
}

TEST(Decoder, RejectsAShortDlc) {
  pipeline::CanFrame frame = pipeline::make_speed_frame(10, 1);
  frame.dlc = 4;
  EXPECT_FALSE(pipeline::decode_wheel_speed(frame).ok);
}

TEST(Decoder, RejectsABadCrc) {
  pipeline::CanFrame frame = pipeline::make_speed_frame(10, 1);
  frame.data[7] = static_cast<std::uint8_t>(frame.data[7] + 1u);
  EXPECT_FALSE(pipeline::decode_wheel_speed(frame).ok);
}
