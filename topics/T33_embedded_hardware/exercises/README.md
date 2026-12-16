# T33 Exercises

## 1. Trace

`ready()` is implemented as `return (regs_.status & 1u) != 0u` and `status` is `volatile`. Why must the compiler reload `status` on each call? Why is that still not a lock between two cores?

## 2. Fix the code

`StatusReg` holds a `volatile std::uint32_t&` and `ready()` masks bit 0. A register whose value is `1` reports ready. Do not copy the register into a non-volatile member.

```cpp
class StatusReg {
 public:
  explicit StatusReg(std::uint32_t reg) : reg_(reg) {}
  bool ready() const { return (reg_ & 1u) != 0u; }
 private:
  std::uint32_t reg_;
};
```

The draft snapshots the value. A later device update is invisible. A compiling solution is `../solutions/volatile_status.cpp`.

## 3. System question

The foreground clears `g_events` with `g_events = g_events & ~1u` while an ISR sets bit 1 with a read-modify-write of the same `volatile uint32_t`. Why can an event be lost even though the object is volatile, and what storage would you use for a count of events instead?
