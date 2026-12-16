# T40 Testing and debugging

## Outcome

You can write a Google Test that fails for the right reason, and a mock that records one expected call. You can turn on AddressSanitizer and UndefinedBehaviorSanitizer and say what a clean run does not prove. You can describe a GDB session, a core dump, and a JTAG halt as three ways to stop a program and look. You know what coverage counts and what a fuzzer is for.

## Why it matters on a system

A pipeline that "works on the happy frame" ships the bug in the short DLC. Tests are how the reject path stays true when someone edits the decoder. A lead wants a test that would fail if the check disappeared, a sanitizer build in CI, and a debugging story that does not depend on `printf` left in the ISR. The mock in this topic is a collaborator, not a way to avoid testing the logic.

## The rule

**Google Test.** `TEST(Suite, Name)` is a function. `EXPECT_EQ(actual, expected)` reports and continues. `ASSERT_EQ` stops the test. The binary returns non-zero if a test fails. This course builds the tests when `CPPTRAINING_TESTS` is on, which is the default. CMake finds a system Google Test or fetches 1.14.0.

**Google Mock.** A `MOCK_METHOD` on a virtual function lets the test set `EXPECT_CALL(...).WillOnce(Return(value))`. If the call does not happen, the test fails. The example scales `read() / 10` and expects one call that returns 3300. The mock is the sensor. The assertion is on the scale. Do not mock the function you are trying to test.

**Sanitizers.** Configure with `-DCPPTRAINING_SANITIZERS=ON`. That adds AddressSanitizer and UndefinedBehaviorSanitizer. ASan finds many out-of-bounds and use-after-free bugs. UBSan finds many signed overflows, misaligned loads, and invalid shifts. They instrument the binary. They do not prove the absence of bugs on inputs you did not run, and they do not replace a data-race review. ThreadSanitizer is a different build. Do not combine it with ASan.

**GDB.** A typical session is `g++ -g`, `gdb ./program`, `break main`, `run`, `bt` after a crash, `print` a local. Optimize less when the line numbers lie (`-O0 -g` for the debug build, and keep an optimized build for timing). A **core dump** (`ulimit -c unlimited`, `coredumpctl` on systemd) is the same inspection after the process is gone: `gdb program core`, then `bt`.

**JTAG** stops a core on a board. You see registers and memory that a host debugger cannot. It is the tool when the bug is a peripheral, a lockup, or a startup path before `printf` works. The host tests in this course do not open a probe. The habit is the same as GDB: a breakpoint on a condition, not a scatter of prints.

**Coverage.** `gcov` / `lcov` say which lines the tests executed. A high percentage with no assertion is not a test. Use coverage to find the reject path you never ran. Do not chase 100% through a generated header.

`strace`, `perf`, `lsof`, `ss`, and the runbooks for a hot CPU, a leak, a hang, and a release-only crash are T48. This topic is the test and the sanitizer you run before you open those tools.

**Fuzzing.** A fuzzer (libFuzzer, AFL) feeds mutated bytes to a parser and watches for crashes and sanitizer failures. The CAN decoder is a good target: DLC, CRC, and counter are the checks a fuzzer should not be able to skip. This topic does not vendor a fuzzer. The lesson is the shape: one function, no interactive input, sanitizers on.

## Pitfalls

- A test that reimplements the function and compares the two copies. It stays green when both are wrong.
- `EXPECT_CALL` without a check on the result. You proved the mock was called and not that the product used the value.
- Debugging only the debug build and shipping `-O2`, where undefined behavior moves.
- Coverage gates that punish deleting dead code.
- A fuzzer build that is not the same parser as production.

## In this folder

- `include/sample/window.hpp` is the code under test.
- `examples/window_demo.cpp` runs it once.
- `tests/window_test.cpp` and `tests/mock_sensor_test.cpp` are the Google Test targets.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
