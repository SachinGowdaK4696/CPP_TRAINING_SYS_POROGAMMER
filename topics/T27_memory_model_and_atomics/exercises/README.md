# T27 Exercises

## 1. Trace

Thread W writes `payload = 42` and then `ready.store(1, memory_order_release)`. Thread R spins on `ready.load(memory_order_acquire)` and then reads `payload`. What edge makes the read of `payload` defined, and what changes if both atomic operations are `memory_order_relaxed`?

## 2. Fix the code

Use `compare_exchange_strong` once to move an atomic from 0 to 1. A second attempt, whose `expected` starts at 0 again, must fail, and after the failure `expected` must be 1. Use `memory_order_acq_rel` on success and `memory_order_acquire` on failure.

```cpp
std::atomic<int> value{0};
value.store(1);
if (value.load() == 0) {
  value.store(1);
}
```

The draft is not atomic as a check-then-act pair. A compiling solution is `../solutions/compare_exchange.cpp`.

## 3. System question

A statistics counter is `fetch_add(relaxed)` and a shutdown flag is a separate atomic. The author stores the flag with `relaxed` after freeing a buffer, and the other thread loads the flag with `relaxed` and then frees the same buffer if it sees the flag. Where is the race, and which two orders fix the flag without pretending the counter publishes the buffer?
