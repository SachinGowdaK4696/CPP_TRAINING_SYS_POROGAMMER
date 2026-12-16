# T29 Exercises

## 1. Trace

`Rail` overrides `Sensor::id`. A `Sensor*` points at a `Rail`. Which function runs, and what implementation detail does the call use on a typical compiler? Is that layout required by the standard?

## 2. Fix the code

Declare and define `read_status` with C linkage so a C translation unit could call the symbol `read_status` with no mangling. Return 3.

```cpp
int read_status() { return 3; }
```

The draft is a normal C++ function. Its symbol is mangled. A compiling solution is `../solutions/extern_c_boundary.cpp`. Inspect it with `nm -C` and without `-C`.

## 3. System question

Two teams share a `.so`. One team enables `-fno-rtti` and the other `dynamic_cast`s across the boundary. What fails, and what virtual calls still work? What do you standardize instead of letting each target pick flags?
