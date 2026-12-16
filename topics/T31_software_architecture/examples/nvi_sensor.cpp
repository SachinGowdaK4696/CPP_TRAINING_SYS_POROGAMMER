#include <iostream>

class Sensor {
 public:
  int read() { return read_impl(); }

 private:
  virtual int read_impl() = 0;
};

class Rail final : public Sensor {
 private:
  int read_impl() override { return 3300; }
};

int main() {
  Rail rail;
  std::cout << "read=" << rail.read() << '\n';
  return rail.read() == 3300 ? 0 : 1;
}
