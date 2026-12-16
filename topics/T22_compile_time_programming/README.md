# T22 Compile-time programming

## Outcome

You can evaluate a function at compile time with `constexpr`, fail the build with `static_assert`, and discard a branch with `if constexpr`. You can build a compile-time lookup table and select an implementation with tag dispatch. You can validate configuration constants before `main` runs.

## Why it matters on a system

Channel counts, scale tables, and protocol limits are known when the firmware is built. Checking them at runtime on every frame is the wrong layer, and a wrong `#if` that does not type-check the discarded arm is how a dormant configuration breaks the night before a release. `static_assert` and `if constexpr` fail in the translation unit that has the bug. A lead wants the illegal configuration to be unrepresentable, or at least unbuildable.

## The rule

A **`constexpr` function** may be evaluated at compile time when its arguments are constant expressions and the body stays within the constexpr rules. In C++17 the body can contain more than a single return: local variables, loops, and conditions are allowed, with restrictions (no `reinterpret_cast`, no virtual calls in the constant evaluation, and so on). A constexpr function is still an ordinary function if you call it with runtime values. `constexpr` on a variable requires a constant initializer.

**`static_assert(cond, "message")`** stops compilation when `cond` is false. The condition is a constant expression. There is no runtime cost. Use it for sizes, alignment, and configuration bounds.

**`if constexpr`** (C++17) discards the untaken branch when the condition is a converted constant expression. The discarded branch is not instantiated. That is how a template can mention `value.size()` only for types that have it, inside a branch guarded by a trait. A discarded branch that is not dependent on a template parameter is still checked more strictly; the useful case is inside a template. The example `describe` is a function template so both branches are valid only for the instantiated type... actually both branches of describe are valid for any T because they don't use T except in the condition. That's fine.

**Lookup tables.** A `constexpr` array can be indexed in a constant expression. Bounds are still your problem: a constexpr function that indexes out of range is undefined if it is not diagnosed, and constant evaluation often diagnoses it. Do not rely on a diagnostic as the only check. Compare the index first if the index is not a literal you control.

**Tag dispatch** passes an empty type (`Checked{}`, `Saturating{}`) so overload resolution picks the policy. The tag is a type, not a runtime enum you can forget to handle in a `switch`. It is the pre-constexpr and the still-useful way to select an algorithm without a virtual call. Tags compose with templates: the tag can be a template parameter instead of a function argument. A runtime enum is the right tool when the choice arrives in a frame.

```cpp
static_assert(scale_of(2) == 4, "lookup");
```

## Pitfalls

- `constexpr` does not mean "always at compile time". A call with a runtime argument runs at runtime. `consteval` (C++20) is the keyword that forces compile-time calls. This course uses `constexpr` and `static_assert`.
- A `static_assert` on a non-dependent false value inside a template fires even when the template is not instantiated, if the compiler parses it as non-dependent. Make the condition depend on the template parameter (`sizeof(T) == 0` is a common trick, or a trait of `T`) when the assert should fire only on use.
- `if constexpr` does not short-circuit runtime conditions. The condition must be a constant expression. A runtime `if` still type-checks both branches.
- Tag dispatch with a forgotten tag is a compile error only if no overload matches. A catch-all template tag will swallow new tags. Do not add one "to make it compile".
- Large constexpr computations increase compile time. A 16-entry scale table is appropriate. A simulated physics step is not.

## In this folder

- `examples/constexpr_table.cpp` indexes a constexpr scale table and uses `if constexpr` to classify a type.
- `examples/tag_dispatch.cpp` selects a checked or saturating limit with an empty tag type.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
