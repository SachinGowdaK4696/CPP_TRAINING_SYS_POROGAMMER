#include <cstdint>
#include <iostream>

volatile std::uint32_t g_events = 0;

void isr_set() { g_events = 1u; }

std::uint32_t foreground_take() {
  const std::uint32_t events = g_events;
  if (events != 0u) {
    g_events = 0u;
  }
  return events;
}

int main() {
  isr_set();
  const std::uint32_t taken = foreground_take();
  std::cout << "taken=" << taken << " left=" << g_events << '\n';
  return (taken == 1u && g_events == 0u) ? 0 : 1;
}
