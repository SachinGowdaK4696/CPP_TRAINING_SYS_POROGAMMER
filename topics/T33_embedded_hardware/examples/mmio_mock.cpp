#include <cstdint>
#include <iostream>

struct Regs {
  volatile std::uint32_t control;
  volatile std::uint32_t status;
  volatile std::uint32_t data;
};

class Uart {
 public:
  explicit Uart(Regs& regs) : regs_(regs) {}

  void enable() { regs_.control = 1u; }

  bool ready() const { return (regs_.status & 1u) != 0u; }

  void write(std::uint32_t value) { regs_.data = value; }

 private:
  Regs& regs_;
};

int main() {
  Regs regs{0u, 1u, 0u};
  Uart uart(regs);
  uart.enable();
  uart.write(0xA5u);
  std::cout << "control=" << regs.control << " data=" << regs.data << '\n';
  return (uart.ready() && regs.control == 1u && regs.data == 0xA5u) ? 0 : 1;
}
