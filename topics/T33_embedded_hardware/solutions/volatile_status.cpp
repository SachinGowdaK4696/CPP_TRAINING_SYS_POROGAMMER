#include <cstdint>
#include <iostream>

class StatusReg {
 public:
  explicit StatusReg(volatile std::uint32_t& reg) : reg_(reg) {}

  bool ready() const { return (reg_ & 1u) != 0u; }

 private:
  volatile std::uint32_t& reg_;
};

int main() {
  volatile std::uint32_t reg = 1u;
  const StatusReg status(reg);
  std::cout << "ready=" << status.ready() << '\n';
  return status.ready() ? 0 : 1;
}
