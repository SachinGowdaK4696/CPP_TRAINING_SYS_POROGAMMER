# T40 Exercises

## 1. Trace

`EXPECT_CALL(sensor, read()).WillOnce(testing::Return(3300))` and `scale_reading` returns `read() / 10`. What does the test expect, and why does the test fail if `scale_reading` never calls `read`?

## 2. Fix the code

The course tests are the fix. `window_sum(20, 22)` is 42. `clamp_to(42, 40)` is 40. `clamp_to(10, 40)` is 10. Those three checks live in `../tests/window_test.cpp` and run under Google Test. The demo in `../examples/window_demo.cpp` is not a substitute: it has no assertion the CI runner can count as a test case.

```cpp
int window_sum(int left, int right) { return left + right; }
```

A correct implementation with no test still fails the review this exercise is about. Read the test file and run `ctest` after configuring the project.

## 3. System question

A crash happens only in an optimized production build. The developer asks for a core dump and also wants to recompile that binary without sanitizers and without `-g` "so it matches production". What do you keep in the production-like build, and what extra artifact do you archive so the core is readable?
