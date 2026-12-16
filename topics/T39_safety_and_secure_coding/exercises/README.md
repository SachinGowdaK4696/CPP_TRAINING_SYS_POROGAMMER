# T39 Exercises

## 1. Trace

`checked_add(INT_MAX, 1, overflow)` returns false. Was `INT_MAX + 1` evaluated? What does `checked_add(20, 22, sum)` store?

## 2. Fix the code

`at` returns the sample at `index` only when `samples` is non-null and `index < length`. Otherwise it returns an empty `optional`. For `{4, 5, 6}`, index 1 yields 5. Index 3 yields empty. A null pointer yields empty. Do not index in the failing cases.

```cpp
int at(const int* samples, std::size_t, std::size_t index) {
  return samples[index];
}
```

The draft is undefined when the pointer is null or the index is past the array. A compiling solution is `../solutions/reject_bad_index.cpp`.

## 3. System question

A safety reviewer and a cybersecurity reviewer both look at a diagnostic command that disables the watchdog. What does each one need to see in the design, and why is "the command is only used in the factory" not enough for either?
