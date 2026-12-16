# T10 Forwarding and type deduction

## Outcome

You can recognize a forwarding reference, apply reference collapsing, and use `std::forward` so an lvalue stays an lvalue and an rvalue stays an rvalue. You can predict what `auto`, `decltype`, and `decltype(auto)` drop and what they keep.

## Why it matters on a system

Factories, emplace helpers, and wrappers that log and then forward into storage show up in every service. The bug is a wrapper that takes `T&&`, then passes the name onward as an lvalue, so the inner function copies when the caller handed it a temporary. The other bug is `auto` on a function that returned a reference: you silently copy, or you bind `decltype(auto)` to a temporary and dangle. Leads ask you to say "deduced `T&&`" rather than "rvalue reference" for a template parameter.

## The rule

**Reference collapsing** has four combinations. A reference to a reference collapses:

- `T& &` and `T& &&` and `T&& &` all become `T&`
- only `T&& &&` stays `T&&`

An lvalue reference in the mix always wins.

A **forwarding reference** (sometimes called a universal reference in older talks) is an rvalue reference to a **cv-unqualified template parameter that is deduced** for this call. `template <typename T> void publish(T&& value)` is one. `void publish(std::string&& value)` is not. `template <typename T> void publish(std::vector<T>&& value)` is not, because the parameter is not a naked `T&&`. A class member `T&&` is not, because nothing is being deduced at the member.

Deduction: pass an lvalue of type `U` and `T` is deduced as `U&`, then `T&&` collapses to `U&`. Pass an rvalue of type `U` and `T` is `U`, so `T&&` is `U&&`.

`std::forward<T>(value)` is a cast to `T&&`. After collapsing, an lvalue argument is cast back to an lvalue reference and an rvalue argument is cast to an rvalue reference. Forward the same `T` you deduced. Do not `std::forward<decltype(value)>` unless you have checked what that names; the parameter `value` is always an lvalue as an expression (it has a name), which is why `std::move(value)` is wrong inside a forwarding function: it would move an lvalue argument too.

```cpp
template <typename T>
void publish(T&& value) {
  sink(std::forward<T>(value));
}
```

**`auto`** uses template argument deduction and then drops references and top-level cv-qualifiers. `const int&` deduced with `auto` becomes `int`. `auto&` keeps the reference and the const. `auto&&` is itself a forwarding reference.

**`decltype(expr)`** is not the same as `auto`. For an unparenthesized name, it is the declared type. For a parenthesized lvalue, it is `T&`. For a function call, it is the declared return type, including a reference.

**`decltype(auto)`** uses `decltype` rules on the initializer or the returned expression. It is how a wrapper returns exactly what the inner call returns, reference and all. If that inner call returns a reference to a local, `decltype(auto)` preserves the dangling reference. It does not make it safe.

## Pitfalls

- Naming a forwarding reference turns it into an lvalue. `sink(value)` always prefers `const T&` if that overload exists, even when the caller passed a temporary. The forward cast is the whole point.
- `std::forward` on the wrong type (always `std::string&&`, for example) moves out of an lvalue the caller expected to keep.
- `auto&& x = function_that_returns_by_value();` is a reference bound to a temporary, and the temporary's life is extended to match `x` because `x` is a local reference. `auto&& member` initialized from a temporary in a constructor does not get that extension for a member. Same lifetime rules as T02.
- `decltype(auto)` that returns `std::forward<T>(param)` from a function is safe to use in the caller when the result refers to the caller's object, and unsafe when the result refers to a temporary created inside the function.

## In this folder

- `examples/forward_and_auto.cpp` forwards a named string and a temporary into two `sink` overloads. `decltype(auto)` keeps a reference returned by `passthrough`, so appending changes `name`. `auto` copies the `const int` behind `source_of`; `decltype(auto)` refers to the original.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
