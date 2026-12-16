#include "pipeline/decoder.hpp"
#include "pipeline/queue.hpp"

#include <gtest/gtest.h>

TEST(BoundedQueue, DropsWhenFull) {
  pipeline::BoundedQueue<2> queue;
  EXPECT_TRUE(queue.try_push(pipeline::make_speed_frame(1, 1)));
  EXPECT_TRUE(queue.try_push(pipeline::make_speed_frame(2, 2)));
  EXPECT_FALSE(queue.try_push(pipeline::make_speed_frame(3, 3)));
  EXPECT_EQ(queue.dropped(), 1);

  pipeline::CanFrame frame;
  EXPECT_TRUE(queue.wait_pop(frame));
  EXPECT_EQ(frame.data[0], 1);
}
