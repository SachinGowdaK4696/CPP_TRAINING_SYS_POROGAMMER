# T01 Language fundamentals

## Outcome

You can pick a type on purpose, trace `if` / `switch` / loops, pass an array bound into a function, and say whether an object is automatic, static, or has namespace scope. You can keep an enumeration from decaying into a bare integer.

## Why it matters on a system

Most field defects that look "deep" start here. A counter declared `static` inside a helper is shared by every caller and, later, by every thread. An `enum` used as an `int` accepts a value that matches no enumerator. Integer division silently drops a remainder that a calibration needed. Leads ask you to trace this before they ask about lock-free code.

## The rule

An object with **automatic storage duration** is created on entry to the block and destroyed on exit. A function-local `static` is initialized once, then lives for the rest of the program. A namespace-scope variable also has static storage duration, and it is initialized before `main` (dynamic initialization order across translation units is a separate hazard, covered in T05).

`enum class` does not convert to an integer implicitly. A `switch` on it should name every enumerator. Adding a `return` after the switch keeps the function defined even if a later cast invents a value; that path is a bug in the caller, and the return value should be treated as a detected fault.

```cpp
enum class Gate { Closed, Open };

const char* to_string(Gate gate) {
  switch (gate) {
    case Gate::Closed: return "closed";
    case Gate::Open: return "open";
  }
  return "unknown";
}
```

A function parameter of type `const int*` does not know the array length. The count is a separate argument. Without it, a "helpful" loop that walks until a zero is a different protocol, and a buffer that contains a zero in the middle is truncated.

Integer division of two `int` values truncates toward zero. `3 / 2` is `1`. If the mean of two samples matters, widen the type or document the truncation.

## Pitfalls

- A function-local `static` is one object for the whole process. It is not "the function's private variable" in the sense of per-caller state, and the initialization guard is thread-safe since C++11 while later mutations are not.
- Shadowing a parameter with a local of the same name compiles and hides the caller's value. `-Wshadow` is not part of the default flags here; still refuse the pattern in review.
- A C `enum` (unscoped) converts to `int` and the other way with a cast. An out-of-range value is not diagnosed.
- Signed overflow is undefined behavior. It is not "wrap around". T03 covers that properly. Do not use a signed loop index that can overflow to terminate a huge scan.
- Order of evaluation of operands is not a license to modify the same scalar twice in one expression. `i = i++ + 1` is undefined.

## In this folder

- `examples/types_control_flow.cpp` counts samples and switches on `enum class Gate`.
- `examples/functions_arrays_storage.cpp` sums a bounded array and shows a function-local `static` advancing on each call.
- Do [exercises/README.md](exercises/README.md) before [solutions/README.md](solutions/README.md).

Interview checkpoint: [interview.md](interview.md).
