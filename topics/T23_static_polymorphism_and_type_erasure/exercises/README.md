# T23 Exercises

## 1. Trace

`struct Rail : Sensor<Rail>` and `Sensor<Derived>::read` calls `read_impl` through a `static_cast`. Is the call virtual? Can you put a `Rail` and a different CRTP sensor in one `std::vector<Sensor<Rail>>`?

## 2. Fix the code

Write an `Add` expression that holds two array-like operands by const reference and adds them in `operator[]`. `add(a, b)[0]` for `{1, 2}` and `{10, 20}` is `11`. Do not allocate a result array.

```cpp
std::array<int, 2> add(std::array<int, 2> a, std::array<int, 2> b) {
  return {a[0] + b[0], a[1] + b[1]};
}
```

The draft is a correct eager add. The exercise wants the lazy sketch instead, evaluated while `a` and `b` are still alive. A compiling solution is `../solutions/expression_add.cpp`.

## 3. System question

A board support package uses CRTP for three sensors and also needs a diagnostic command that polls every sensor by name at runtime. What mechanism polls them, and what do you refuse to do with the CRTP base?
