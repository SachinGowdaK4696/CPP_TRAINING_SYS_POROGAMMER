#include <iostream>
#include <string>

class Sensor {
 public:
  Sensor(std::string name, int id) : name_(std::move(name)), id_(id) {}
  const std::string& name() const { return name_; }
  int id() const { return id_; }

 private:
  std::string name_;
  const int id_;
};

int main() {
  const Sensor sensor("rail", 7);
  std::cout << sensor.name() << '=' << sensor.id() << '\n';
  return (sensor.name() == "rail" && sensor.id() == 7) ? 0 : 1;
}
