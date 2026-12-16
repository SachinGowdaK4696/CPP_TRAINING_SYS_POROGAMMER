# T16 Exercises

## 1. Trace

`std::vector<int> v{1, 2, 3, 2}; auto end = std::remove(v.begin(), v.end(), 2);` What is `v.size()` after `remove` returns, and what does `end` point at relative to the kept elements?

## 2. Fix the code

Sum `{1, 2, 3, 4}` with `std::accumulate`. The initial value must be an `int` so the total is `10`, not a wrapped narrow type. Do not write the loop by hand.

```cpp
int total = 0;
for (int value : samples) {
  total += value;
}
```

A compiling solution is `../solutions/accumulate_prefix.cpp`.

## 3. System question

A decode path sorts a small vector of timestamps on every frame "to be safe" and then `lower_bound`s. The producer already emits timestamps in order, and a violation of that order is a fault. Where should the sort live, and what should the real-time path do instead of sorting?
