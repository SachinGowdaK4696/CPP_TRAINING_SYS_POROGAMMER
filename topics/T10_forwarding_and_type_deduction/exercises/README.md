# T10 Exercises

## 1. Trace

`template <typename T> void relay(T&& value);` is called with an lvalue `std::string name`. What is `T`, and what is the type of the parameter `value` after reference collapsing?

## 2. Fix the code

`relay` must call `sink` so that an lvalue `std::string` selects the `const std::string&` overload and a temporary selects `std::string&&`. The lvalue argument must still compare equal to its original text after `relay` returns.

```cpp
template <typename T>
void relay(T&& value) {
  sink(std::move(value));
}
```

`std::move` steals from the lvalue the caller still uses. A compiling solution is `../solutions/relay.cpp`. `kept` must remain `"kept"`.

## 3. System question

A helper is written `auto sample = driver.read();` and `read` returns `const Sample&` to a member updated by the device thread. The author wanted a consistent snapshot. Did `auto` take a snapshot? What did they actually get, and what would `const auto&` and a by-value return each mean for a concurrent device?
