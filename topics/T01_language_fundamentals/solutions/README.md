# T01 Solutions

## 1. Trace

`calls` has static storage duration and namespace scope. `seen` has static storage duration and is initialized once. `x` is automatic.

First `touch(10)`: `calls == 1`, `seen == 1`, return `11`.

Second `touch(10)`: `calls == 2`, `seen == 2`, return `12`.

## 2. Fix the code

See [classify_storage.cpp](classify_storage.cpp).

- `next_id` keeps `id` as a function-local `static`, so the two calls return `1` and `2`.
- The mean uses integer division on purpose: `(3 + 8) / 2` is `5`. The operands are added as `int` first. Writing `/ 2.0` converts the sum, then the function still returns `int` and truncates again, and it does not document the policy. Overflow of `a + b` is still the caller's problem for large inputs; this exercise's inputs are small.
- The loop condition is `i < 3`, so the index stays inside the array. The original `i <= 3` was an out-of-bounds read.

## 3. System question

C++11 makes the *initialization* of a function-local `static` race-free: exactly one thread initializes it, and others wait. Increments after that are ordinary writes to a non-atomic `int`. Two threads doing `++seen` is a data race and undefined behavior.

If the counter must stay correct and the log path cannot take a mutex, use `std::atomic<int>` with `fetch_add`. That is a later topic (T27). A relaxed add is enough for a counter whose only job is a total, as long as you do not use the counter to publish other data. If the exact total can be lossy, a per-thread counter flushed occasionally is another bounded design. "Magic static" does not cover any of those choices.
