#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Sensor {
  virtual ~Sensor() = default;
  virtual int read() const = 0;
};

struct Rail final : Sensor {
  int read() const override { return 3300; }
};

std::unique_ptr<Sensor> make_sensor(const std::string& name) {
  if (name == "rail") {
    return std::make_unique<Rail>();
  }
  return nullptr;
}

struct Scale {
  virtual ~Scale() = default;
  virtual int apply(int raw) const = 0;
};

struct Identity final : Scale {
  int apply(int raw) const override { return raw; }
};

struct Milli final : Scale {
  int apply(int raw) const override { return raw / 1000; }
};

struct Volts {
  explicit Volts(int millivolts) : millivolts(millivolts) {}
  int millivolts;
};

struct LegacyVolts {
  int whole;
};

LegacyVolts adapt(Volts volts) { return LegacyVolts{volts.millivolts / 1000}; }

int main() {
  std::unique_ptr<Sensor> sensor = make_sensor("rail");
  const Identity identity;
  const Milli milli;
  const Scale* scale = &milli;
  const int shown = scale->apply(sensor->read());
  const LegacyVolts legacy = adapt(Volts{shown * 1000});
  std::cout << "shown=" << shown << " legacy=" << legacy.whole << '\n';
  return (sensor && shown == 3 && legacy.whole == 3 && identity.apply(5) == 5) ? 0 : 1;
}
