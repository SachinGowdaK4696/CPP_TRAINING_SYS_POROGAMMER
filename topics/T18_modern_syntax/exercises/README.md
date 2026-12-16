# T18 Exercises

## 1. Trace

`std::vector<int> a(2); std::vector<int> b{2};` What is `a.size()`, `b.size()`, and `b[0]`?

## 2. Fix the code

Build a `vector<int>` with elements 1, 2, 3 using braces. Build a `string` from the characters `adc` using braces. Convert `values.size()` to `int` with an explicit `static_cast` after you accept that a checked narrowing is the point of the exercise. Do not write `int count{values.size()}`, which is ill-formed narrowing on this platform.

```cpp
std::vector<int> values(1, 2, 3);
int count{values.size()};
```

The parentheses call is not three elements, and it may not compile. A compiling solution is `../solutions/no_narrowing.cpp`.

## 3. System question

A status API returns `int` and is not `[[nodiscard]]`. Call sites log only when they remember. The team also uses exceptions for allocation failure. How would you mark the status return, and what would you not try to solve with the attribute?
