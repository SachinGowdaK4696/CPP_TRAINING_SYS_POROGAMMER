#include <iostream>
#include <memory>

struct Sensor {
  virtual ~Sensor() = default;
  virtual int id() const { return 1; }
};

struct Rail final : Sensor {
  int id() const override { return 2; }
};

extern "C" int plain_id() { return 7; }

int main() {
  std::unique_ptr<Sensor> sensor = std::make_unique<Rail>();
  const int virtual_id = sensor->id();
  const int c_id = plain_id();
  std::cout << "virtual=" << virtual_id << " c=" << c_id << '\n';
  return (virtual_id == 2 && c_id == 7) ? 0 : 1;
}
