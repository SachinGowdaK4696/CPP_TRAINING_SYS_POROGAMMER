# T04 Exercises

## 1. Trace

This header is included by `a.cpp` and `b.cpp`. `a.cpp` also defines `int bias() { return 1; }` and calls `adjust(3)`. `b.cpp` calls `adjust(3)` and defines nothing else. What does the linker do?

```cpp
#ifndef ADJUST_H
#define ADJUST_H
int adjust(int v) { return v + 1; }
#endif
```

## 2. Fix the code

The same helper must be usable from more than one translation unit. Put it in a header without causing a multiple-definition error, and call it from a program that clamps `-4` to `0` and leaves `4` alone.

```cpp
#ifndef CLAMP_H
#define CLAMP_H
int clamp_to_nonnegative(int value) { return value < 0 ? 0 : value; }
#endif
```

A compiling solution is `../solutions/clamp.hpp` included by `../solutions/inline_header_user.cpp`.

## 3. System question

A logging header does `#define LOG(msg) do { if (g_verbose) printf("%s\n", msg); } while (0)` and every module includes it. `g_verbose` is a mutable `int` defined in the header. Name the ODR issue, the macro issues, and the linkage you would use if verbose really is one process-wide flag set before threads start.
