#include <atomic>
#include <iostream>

struct Watchdog {
  int limit = 3;
  int ticks = 0;
  bool tripped = false;

  void kick() { ticks = 0; }

  void tick() {
    ++ticks;
    if (ticks > limit) {
      tripped = true;
    }
  }
};

void isr_note(std::atomic<int>& pending) { pending.store(1, std::memory_order_release); }

int main() {
  Watchdog watchdog;
  watchdog.tick();
  watchdog.kick();
  watchdog.tick();

  std::atomic<int> pending{0};
  isr_note(pending);
  const int seen = pending.exchange(0, std::memory_order_acq_rel);
  std::cout << "tripped=" << watchdog.tripped << " seen=" << seen << '\n';
  return (!watchdog.tripped && seen == 1 && pending.load() == 0) ? 0 : 1;
}
