# T22 Solutions

## 1. Trace

The `static_assert` requires `scale_of(2)` to be a constant expression equal to 4, which indexes the table at compile time. `scale_of(n)` with a runtime `n` still compiles because a constexpr function may be called at runtime. The runtime call does not get a compile-time bounds check. `examples/constexpr_table.cpp` asserts index 2 and also calls index 3 at runtime, both in range.

## 2. Fix the code

See [config_assert.cpp](config_assert.cpp). `kMaxChannels` is `constexpr`. `channel_ok` requires `count > 0 && count <= kMaxChannels`. The asserts lock 4 as valid, 0 as invalid, and 5 as invalid. Those checks run at compile time. The runtime call `channel_ok(2)` is the ordinary function.

## 3. System question

`#if` deletes the other arm before type checking, so a removed field stays broken until someone enables the macro. `if constexpr` on a template, or two functions selected by tag types, keeps both arms in the language. A test TU can instantiate both tags and the build fails when either arm is wrong. The binary for one board still contains only the arm it instantiates if the other is never used.

A runtime flag is required when the same image must switch policy without a rebuild, for example a calibration bit in EEPROM. Then both functions are compiled, the flag is a value, and the illegal combination is rejected at startup with a fault rather than with a cast to a tag.
