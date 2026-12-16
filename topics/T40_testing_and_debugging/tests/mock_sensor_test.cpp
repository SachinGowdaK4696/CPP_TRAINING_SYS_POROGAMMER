#include <gmock/gmock.h>
#include <gtest/gtest.h>

class Sensor {
 public:
  virtual ~Sensor() = default;
  virtual int read() = 0;
};

class MockSensor : public Sensor {
 public:
  MOCK_METHOD(int, read, (), (override));
};

int scale_reading(Sensor& sensor) { return sensor.read() / 10; }

TEST(ScaleReading, UsesTheMockOnce) {
  MockSensor sensor;
  EXPECT_CALL(sensor, read()).WillOnce(testing::Return(3300));
  EXPECT_EQ(scale_reading(sensor), 330);
}
