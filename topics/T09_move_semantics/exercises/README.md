# T09 Exercises

## 1. Trace

`std::string a = "adc"; std::string b = std::move(a);` then the program destroys `a` and `b` without reading `a` again. Is destroying `a` defined? Is `a.empty()` required to be true before the destructor?

## 2. Fix the code

`make_label` should return a `std::string` by value and must not `std::move` the local. The caller then moves that string into another `std::string` and afterwards assigns `"unused"` to the moved-from object. The moved-to string is `sensor-4` when the id is `4`.

```cpp
const std::string& make_label(int id) {
  std::string label = "sensor-" + std::to_string(id);
  return std::move(label);
}
```

Returning a reference to the local is undefined if the caller uses it. Do not compile this version. A compiling solution is `../solutions/return_by_value.cpp`.

## 3. System question

A driver stores `Buffer&& pending_` bound in the constructor from a by-value parameter that was `std::move`d into the reference. The constructor returns, the caller drops its buffer, and the interrupt-side code reads `pending_`. What category mistake is this, and what member type should own the bytes?
