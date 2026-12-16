# T04 Interview

## Q1. What is the difference between a declaration and a definition?

**Strong answer.** A declaration introduces a name and a type so other code can use it. A definition actually creates the entity: the function body, the storage for a variable, or the class body. `int f(int);` may appear many times. The non-inline definition of `f` may appear once in the program. A header is the usual place for declarations. The `.cpp` is the usual place for the single definition.

**Weak signal.** "The header is the definition and the cpp includes it."

**Follow-up.** When is a function body in a header legal?

## Q2. What does an include guard prevent, and what does it not prevent?

**Strong answer.** It prevents the preprocessor from inserting the header's text twice into the *same* translation unit, which would redefine a class. It does nothing across TUs. Each TU that includes the header still sees the contents. That is why a non-inline function defined in the guarded header produces a duplicate symbol at link time.

**Weak signal.** "Include guards make the header safe to define functions in."

**Follow-up.** How is that different from `inline`?

## Q3. Two TUs include this header. What happens at link time?

```cpp
#ifndef DEMO_H
#define DEMO_H
int next_id() { return 1; }
#endif
```

**Strong answer.** Each TU gets its own definition of `next_id` with external linkage. The linker reports a multiple definition. The guard only helped inside one TU. The fix is `inline int next_id()`, or a declaration in the header and one definition in a single `.cpp`. Both fixes are valid; `inline` is appropriate when the function is a tiny header-only helper and every copy is identical.

**Weak signal.** "The include guard means only one TU gets the function."

**Follow-up.** If the two copies of an `inline` function are not identical, who diagnoses it?

## Q4. Why is a function-like `MAX` macro a defect in new C++?

**Strong answer.** The preprocessor substitutes text. Arguments are evaluated every time they appear in the replacement, so a side effect runs more than once. There is no type check at the macro definition. A `constexpr` function, or `std::max` from `<algorithm>`, evaluates arguments once and participates in overload resolution. I keep macros for include guards, conditional compilation at a C boundary, and the rare token-paste case, and I name them so they cannot clash.

**Weak signal.** "Parentheses around every argument make the macro safe."

**Follow-up.** What still goes wrong with a fully parenthesized macro if the argument is `i++`?

## Q5. You are reviewing a header that declares `extern int g_log_level;` and a `.cpp` that defines it. Another engineer wants the variable moved into the header as `int g_log_level = 1;` for "header-only" convenience. What do you say?

**Strong answer.** A non-inline, non-const definition in the header is an ODR break as soon as two TUs include it. C++17 allows `inline int g_log_level = 1;` with one external object. I still question a mutable global: who publishes writes, and is initialization order across TUs a requirement? If the level is fixed at compile time, `constexpr` or an anonymous-namespace constant is enough and has internal linkage. If it is runtime configuration, construct it in one place and pass it down.

**Weak signal.** "Header-only is always better, so inline the global."

**Follow-up.** What linkage does `const int k = 1;` at namespace scope have in a C++ header?

## Q6. A C file and a C++ file share a function. The link fails with an undefined reference to a mangled name. What is the actual mismatch?

**Strong answer.** C++ encodes the parameter types in the symbol name. C does not. The C++ declaration needs `extern "C"` to ask for C linkage, and the signature must match exactly because the linker will not catch a `long` versus `int` mismatch. The declaration belongs in a header wrapped in `extern "C"` and included by both languages. This is the ABI edge that T29 and T33 come back to. The fix is not to "turn off mangling" for the whole TU.

**Weak signal.** "C++ cannot call C."

**Follow-up.** Can an `extern "C"` function be overloaded?
