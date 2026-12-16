# T40 Solutions

## 1. Trace

The test expects `scale_reading` to return 330, which is 3300 / 10, and it expects `read` to be called once. If `read` is not called, Google Mock fails the expectation even if the function returns 330 by hard-coding it. That is the point of the mock: the collaborator was actually used. `tests/mock_sensor_test.cpp` is that test.

## 2. Fix the code

The implementation in `../include/sample/window.hpp` is the arithmetic. The proof is `../tests/window_test.cpp`: small values sum to 42, a value under the limit is unchanged, and a value over the limit clamps. `examples/window_demo.cpp` prints the same numbers for a human. CI should run the test binary, not the demo.

The sum of 20 and 22 does not overflow `int`. A test that added `INT_MAX` and `1` would be undefined behavior unless it used the checked add from T39. Do not write that test against `window_sum`.

## 3. System question

Keep the production optimization level so the bug does not move. Archive the unstripped binary, or a separate file of debug symbols for that exact build, next to the core. `gdb` needs those symbols to turn addresses into function names. Rebuilding later with different flags is a different program. Sanitizers can be a second CI build. They are not required in the image that produced the core, and turning them on changes timing and memory. `-g` in production is often acceptable if the symbols are stripped into a file you keep. The core without symbols is a hex dump.
