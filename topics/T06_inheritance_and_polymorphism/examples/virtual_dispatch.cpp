#include <iostream>
#include <memory>
#include <string>

class Sensor {
 public:
  virtual ~Sensor() = default;
  virtual std::string read() const = 0;
};

class RailSensor final : public Sensor {
 public:
  std::string read() const override { return "3300"; }
};

int main() {
  std::unique_ptr<Sensor> sensor = std::make_unique<RailSensor>();
  const std::string value = sensor->read();
  std::cout << "read=" << value << '\n';
  return value == "3300" ? 0 : 1;
}
