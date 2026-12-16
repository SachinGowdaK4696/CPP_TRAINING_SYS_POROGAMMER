# T34 Exercises

## 1. Trace

Low holds the mutex and still has work. High blocks on that mutex. Mid is ready and outranks Low. Who runs if the mutex does not inherit priority? Who runs if Low is boosted to High's priority?

## 2. Fix the code

A watchdog trips when `ticks` exceeds 2. `tick` increments. `kick` clears the count. The sequence tick, tick, kick, tick, tick, tick must trip. The two ticks before the kick must not trip by themselves; the solution's final state is what `main` checks, so structure the kicks so the end state is tripped and a kick actually cleared the earlier ticks.

```cpp
struct Watchdog {
  void tick() {}
  void kick() {}
};
```

A compiling solution is `../solutions/kick_watchdog.cpp`.

## 3. System question

The control task kicks the watchdog and then tries to allocate a log line if a sensor was late. The allocation sometimes takes longer than the watchdog period. How do you keep the kick honest and the log from extending the worst case?
