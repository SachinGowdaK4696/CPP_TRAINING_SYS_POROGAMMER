# T21 Exercises

## 1. Trace

`fold_sum(1, 2, 3, 4)` uses `(values + ...)`. What is the result? Why is `fold_sum()` with no arguments a different question?

## 2. Fix the code

`double_it` must exist only for integral `T`, return `T`, and multiply by 2. Calling it with `21` returns `42`. Do not provide an overload for `double`.

```cpp
template <typename T>
T double_it(T value) {
  return value * 2;
}
```

A compiling solution is `../solutions/enable_if_double.cpp`. The unconstrained template would also accept `double`. The point of the exercise is the constraint, even though the solution's `main` only calls it with `int`.

## 3. System question

`swap(a, b)` is written as `std::swap(a, b)` for a frame type that defines its own `swap` in namespace `proto` to exchange buffers without copying. What is not found, and what two-line pattern finds the frame's swap when it exists and `std::swap` otherwise?
