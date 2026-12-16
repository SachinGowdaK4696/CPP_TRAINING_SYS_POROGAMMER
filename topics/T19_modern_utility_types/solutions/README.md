# T19 Solutions

## 1. Trace

`has_value()` is false. The optional is disengaged. `*port` is undefined behavior. `value()` would throw `std::bad_optional_access`. `value_or(-1)` would return `-1` without throwing. `examples/optional_variant_view.cpp` checks `has_value` through contextual conversion and only dereferences the engaged optional.

## 2. Fix the code

See [visit_reading.cpp](visit_reading.cpp). `std::visit` runs the generic lambda on the active alternative. `if constexpr` selects `to_string` for `int` and returns the string otherwise. The explicit trailing return type is `std::string`. The active value `"3.3"` is returned as text. No alternative is fetched with `get`.

## 3. System question

The logger must store an owning copy: a `std::string` or a fixed buffer filled before it returns to the decoder. The view dies logically as soon as the frame buffer is overwritten, and the later format reads whatever bytes are there now, or worse if the vector reallocated.

A `string_view` parameter is still the right API for a helper that finishes before the decoder reuses the buffer: `decode_name(std::string_view bytes)` that returns an `int` or copies out the fields it needs. The view is a borrow for the call, not a value the logger keeps.
