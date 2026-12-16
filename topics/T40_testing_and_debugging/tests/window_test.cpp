#include "sample/window.hpp"

#include <gtest/gtest.h>

TEST(WindowSum, AddsSmallValues) {
  EXPECT_EQ(window_sum(20, 22), 42);
}

TEST(ClampTo, LeavesValuesUnderTheLimit) { EXPECT_EQ(clamp_to(10, 40), 10); }

TEST(ClampTo, CapsValuesOverTheLimit) { EXPECT_EQ(clamp_to(42, 40), 40); }
