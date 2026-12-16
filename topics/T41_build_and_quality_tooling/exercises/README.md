# T41 Exercises

## 1. Trace

`examples/standard_probe.cpp` static-asserts `__cplusplus >= 201703L`. What fails if someone configures the same source as C++14? What does a passing probe not say about warning flags?

## 2. Fix the code

The probe is already the program. Build this repository with warnings and confirm the probe target compiles. Then write down, in your own notes, the exact configure line you would put in CI so sanitizers are on for a second job and off is not an accident. Compare with the root `README.md`.

```bash
g++ topic.cpp
```

That line is not the course build. It does not pass `-Wall -Wextra -Wpedantic`, it does not set the standard, and it does not build the other targets.

## 3. System question

A firmware image grew by 40 KB after a logging change and no longer fits in the flash region named in the linker script. Which artifact do you open, and what do you refuse to do as the first fix?
