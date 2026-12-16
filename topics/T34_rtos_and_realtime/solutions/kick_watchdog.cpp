#include <iostream>

struct Watchdog {
  int limit = 2;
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

int main() {
  Watchdog watchdog;
  watchdog.tick();
  watchdog.tick();
  watchdog.kick();
  watchdog.tick();
  watchdog.tick();
  watchdog.tick();
  std::cout << "tripped=" << watchdog.tripped << '\n';
  return watchdog.tripped ? 0 : 1;
}
