# T19 Exercises

## 1. Trace

`std::optional<int> port = parse_port("ephemeral");` where that input returns `std::nullopt`. What does `port.has_value()` return? What is wrong with `*port`?

## 2. Fix the code

`reading` is a `std::variant<int, std::string>` holding the string `"3.3"`. Use `std::visit` to produce a `std::string`. The `int` arm formats with `std::to_string`. The string arm returns the string. Do not call `std::get<int>`.

```cpp
std::variant<int, std::string> reading{std::string("3.3")};
std::string text = std::get<int>(reading) == 0 ? "" : "";
```

`get<int>` throws `std::bad_variant_access` here. A compiling solution is `../solutions/visit_reading.cpp`.

## 3. System question

A decoder returns `std::string_view` into a `std::vector<std::uint8_t>` frame buffer that is reused on the next read. A logger stores the view and formats it after the next read. What should the logger store, and when is a `string_view` parameter still the right API for the decoder's helper?
