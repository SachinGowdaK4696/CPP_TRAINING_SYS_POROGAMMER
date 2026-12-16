# T21 Advanced generic programming

## Outcome

You can expand a parameter pack with a fold expression, constrain a function with `enable_if` or a trait, and detect a member with `void_t`. You can say where argument-dependent lookup looks, and why a using-declaration changes it.

## Why it matters on a system

Generic logging, serialization, and "does this type have `size()`" checks are the tools that keep one implementation for many frame types. The defects are a fold over an empty pack, a trait that is true for the wrong reason, and an ADL call that finds a different `swap` or `id_of` than the one you tested. Leads ask which overload is viable, not whether templates are "compile-time duck typing" as a slogan.

## The rule

A **parameter pack** `Ts...` is zero or more types or values. It expands where the language allows a list: function arguments, base classes, initializers. A **fold expression** (C++17) reduces a pack with an operator:

```cpp
template <typename... Ts>
auto fold_sum(Ts... values) {
  return (values + ...);
}
```

This is a unary right fold. An empty pack is ill-formed for `+` because there is no identity in the fold itself. A binary fold `(values + ... + 0)` is valid for an empty pack and returns `0`. Folds of `&&` and `||` short-circuit the way the built-in operators do. A fold of `+` evaluates every operand.

**SFINAE** (substitution failure is not an error) means that when substituting into a function template's signature fails, that overload is discarded instead of failing the program. The body is not in the immediate context. A failure in the body is a hard error. `std::enable_if_t<Condition, T>` is ill-formed when `Condition` is false, so it drops the overload when it appears in the signature (return type or a default template parameter).

```cpp
template <typename T>
std::enable_if_t<std::is_integral_v<T>, T> double_it(T value);
```

`double_it(1.5)` does not find this overload. It is not a runtime check.

**`void_t`** maps any well-formed type list to `void`. A partial specialization that mentions `decltype(std::declval<T>().size())` inside `void_t` is selected only when that expression is valid. That is detection idiom. `declval<T>()` is a stand-in in unevaluated context. You never call it at runtime.

**Type traits** in `<type_traits>` are the standard queries: `is_integral`, `is_same`, `decay`, `invoke_result`. The `_v` and `_t` variable and alias templates are the ones to use. Do not reimplement `std::is_trivially_copyable` by hand.

**ADL** looks for functions in the namespaces associated with the argument types, in addition to ordinary lookup. That is how `swap(a, b)` finds `proto::swap` when `a` is `proto::Frame`, if you call it as an unqualified `swap` and `std::swap` is visible via `using std::swap`. A qualified call `std::id_of(frame)` does not use ADL. Inside a template, an unqualified call to a function that depends on a template parameter is looked up at instantiation in the associated namespaces. That is why `read_id` finds `proto::id_of` without a qualifier.

## Pitfalls

- SFINAE in the function body does not discard the overload. The error is huge and the overload was selected. Put the constraint in the signature. C++20 concepts do this more clearly; the idea is the same.
- A trait that uses `sizeof(T::size())` by accident instantiates and can have side effects in older detection patterns. `void_t` plus `decltype` in an unevaluated operand is the C++17 pattern.
- ADL finds too much. A function named `begin` in a namespace can be picked up for an argument of that namespace's type and surprise a range loop written as unqualified `begin`. Prefer member `begin` or qualify when you mean the standard one.
- Folding `<<` for logging looks tempting and associates in a way that is hard to read. A pack expansion in a context you can debug is better than a clever fold when the next reader is on call.
- `enable_if` on two overloads that differ only by a default template parameter can become ambiguous if both conditions are true. Make the conditions mutually exclusive.

## In this folder

- `examples/fold_and_traits.cpp` sums a pack and detects `size()` with `void_t`.
- `examples/adl_lookup.cpp` finds `proto::id_of` from an unqualified call inside a template.
- Exercises: [exercises/README.md](exercises/README.md).

C++20 concepts replace most new `enable_if`. Existing C++17 codebases still use SFINAE. Read both.

Interview checkpoint: [interview.md](interview.md).
