# T04 Compilation fundamentals

## Outcome

You can separate a declaration from a definition, give a header one include guard, choose internal versus external linkage, and explain the One Definition Rule. You can say why a function-like macro is a worse default than a `constexpr` or `inline` function.

## Why it matters on a system

Firmware and services are many translation units linked together, often with C code. The failures are duplicate symbols, an ODR violation the linker does not always catch (two different `inline` function bodies, or a macro that changes meaning based on include order), and a header that defines a non-inline function so the second TU fails the link. A lead wants to hear "same token sequence in every TU" rather than "the linker will save us".

## The rule

A **translation unit** is a source file after preprocessing. The compiler produces an object file per TU. The linker resolves external symbols.

A **declaration** introduces a name. A **definition** provides the entity. `int add(int);` is a declaration. `int add(int v) { return v; }` is a definition. A non-inline function with external linkage may be defined once in the program. A variable with external linkage follows the same rule.

**Linkage.** External linkage means other TUs can name it (`extern`, and ordinary functions at namespace scope). Internal linkage means the name is local to the TU: an anonymous namespace, or `static` on a namespace-scope function or variable. Use an anonymous namespace for helpers that must not become part of the ABI.

**ODR.** A non-inline function or variable with external linkage has exactly one definition. A class, template, or `inline` function may be defined in multiple TUs, but every definition must be the same (the same sequence of tokens, with names bound the same way). Include guards do not satisfy the ODR by themselves. They only stop a header being processed twice in *one* TU. `inline` on a function permits identical definitions in multiple TUs and picks one at link time. Since C++17, an `inline` variable does the same for a namespace-scope variable.

**Macros** are text substitution before the compiler sees types. `#define MAX(a, b) ((a) > (b) ? (a) : (b))` evaluates an argument twice, so `MAX(i++, j)` increments twice on one path. A `constexpr` function evaluates each argument once and has a type. Include a macro header only when you are at a C boundary or you need a compile-time token paste. Name macros in a project-specific way so they do not collide.

```cpp
constexpr int square(int value) { return value * value; }
```

Header hygiene: an include guard (`#ifndef` / `#define` / `#endif`) or `#pragma once` (a common extension, not required by the standard). The header *declares* functions that are defined in exactly one `.cpp`, or it defines them `inline` / as templates. Do not put a non-inline function body in a header that more than one TU includes.

`const` namespace-scope objects have internal linkage by default in C++ (unlike C). A `const int k = 1;` in a header is a separate object per TU, which is fine for a true constant. A mutable global in a header is a duplicate symbol unless it is `inline` (C++17) or `extern` in the header and defined once in a `.cpp`.

## Pitfalls

- Two TUs that each define `int counter = 0;` at namespace scope fail at link time with a multiple-definition error. That is the lucky case. Two TUs with different bodies of an `inline` function are an ODR violation and are not required to be diagnosed.
- Include order that changes a macro (`#define MIN` before or after a Windows header, for example) changes the program. That is why macro names should be loud and scoped.
- A declaration in a header that does not match the definition (`int add(int);` versus `long add(int)`) is a type mismatch. With C linkage, a mismatch is especially sharp because there is no mangled signature to catch it (T29).
- "I included the `.cpp`" compiles the definitions into every TU. Do not do it.
- Dynamic initialization order of namespace-scope objects across TUs is unspecified. The next topic's initialization rules are the local case; the cross-TU case is "do not depend on it".

## In this folder

- `examples/version.hpp` is included by three TUs. `api_version` is `inline`. `add_offset` and `scale` are declared in the header and defined in `odr_a.cpp` and `odr_b.cpp`.
- `examples/macros_and_linkage.cpp` uses `constexpr` and an anonymous namespace instead of a macro and a global helper.
- Exercises: [exercises/README.md](exercises/README.md).

Build the multi-file example as the target `T04_odr_demo`.

Interview checkpoint: [interview.md](interview.md).
