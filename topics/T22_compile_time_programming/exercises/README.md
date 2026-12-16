# T22 Exercises

## 1. Trace

`constexpr int kScale[4] = {1, 2, 4, 8}; constexpr int scale_of(int index) { return kScale[index]; }` What does `static_assert(scale_of(2) == 4)` check, and does `scale_of(n)` with a runtime `n` still compile?

## 2. Fix the code

`kMaxChannels` is 4. A constexpr function `channel_ok` is true only when the count is from 1 through 4 inclusive. `static_assert` the upper bound, reject 0, and reject 5. `main` may still call `channel_ok(2)` at runtime.

```cpp
const int kMaxChannels = 4;
bool channel_ok(int count) { return count <= kMaxChannels; }
```

The draft accepts 0 and any negative count, and nothing is checked at compile time. A compiling solution is `../solutions/config_assert.cpp`.

## 3. System question

A driver selects a saturating or a wrapping ADC conversion with `#if SATURATE`. The discarded arm has not compiled in months and uses a removed field. How do `if constexpr` and tag dispatch change the way both arms stay honest, and when is a runtime flag still required?
