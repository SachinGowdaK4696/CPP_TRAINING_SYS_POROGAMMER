#include <iostream>
#include <memory>

class Device {
 public:
  Device();
  ~Device();
  int id() const;

 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};

struct Device::Impl {
  int id = 4;
};

Device::Device() : impl_(std::make_unique<Impl>()) {}
Device::~Device() = default;
int Device::id() const { return impl_->id; }

int main() {
  const Device device;
  std::cout << "id=" << device.id() << '\n';
  return device.id() == 4 ? 0 : 1;
}
