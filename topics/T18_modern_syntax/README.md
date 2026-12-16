# T18 Modern syntax and initialization

## Outcome

You can initialize with braces and predict when that is aggregate initialization, list initialization, or an `initializer_list`. You can see a narrowing conversion get rejected. You can use structured bindings, `if` and `switch` initializers, `[[nodiscard]]`, and an inline variable.

## Why it matters on a system

Most of this is how APIs are written so misuse fails at compile time. Braces reject a silent narrowing of a size to `int`. `[[nodiscard]]` rejects a dropped error code. An `if` initializer keeps a lock or a parsed value in the smallest scope. A lead looks for the conversion you allowed, not for the keyword.

## The rule

**List initialization** uses braces. If a constructor takes `std::initializer_list<T>`, that constructor wins over other constructors when you pass a brace list of `T`. That is why `std::vector<int> v{10}` has one element of value 10, while `std::vector<int> v(10)` has ten value-initialized elements. Prefer braces for objects, and parentheses when you mean the count constructor of a standard container.

**Narrowing** is ill-formed in list initialization. `int x{1.5}` does not compile. `int x = 1.5` truncates and is well-formed. A conversion from `size_t` to `int` is narrowing if not every value of `size_t` fits in `int`, which it does not on a 64-bit platform. Write an explicit `static_cast` at the boundary where you have checked the range, not a brace init that you then "fix" by removing the braces.

**Aggregate initialization** applies to aggregates: no user-declared constructors, no private data, no virtuals, no base classes before C++17 (C++17 allows public bases). `Sample s{7, 3300}` initializes members in order.

**Structured bindings** (C++17) unpack a tuple-like object, an array, or an aggregate's public members. `auto [id, value] = sample;` copies. `auto& [id, value] = sample;` refers. The names are not independent variables you can capture by reference in the obvious way in C++17; treat them as aliases for the binding.

**`if` and `switch` initializers** declare a variable in the condition scope:

```cpp
if (int parsed = parse_id("adc"); parsed > 0) {
  id = parsed;
}
```

`parsed` is not visible after the `if`. That replaces an outer dummy variable.

**Attributes.** `[[nodiscard]]` on a function means a discarded return value is a warning (implementations treat it as a warning, and this course builds with `-Wall`, so it fails the "clean build" goal if you discard it). `[[maybe_unused]]` silences an unused warning when a parameter exists for an API. `[[fallthrough]]` marks an intentional switch fallthrough. Attributes do not change the type system beyond that.

**Inline variables** (C++17) allow a namespace-scope variable to be defined in a header and included in multiple TUs without an ODR break, the same idea as an inline function. `inline constexpr int kLimit = 4;` in a header is the usual form. A non-inline `int g = 1;` in a header is the T04 bug.

## Pitfalls

- `initializer_list` elements are `const`. You cannot move out of them. A function taking `initializer_list<std::string>` copies the strings.
- `vector<int>{n}` versus `vector<int>(n)` will keep causing bugs. Name the count at the call if the parentheses form is what you mean, and comment it.
- Structured bindings do not create references you can return. Returning `id` from `auto& [id, value] = local;` returns a copy if the return type is by value, or dangles if you return `int&` bound to a member of a local.
- `[[nodiscard]]` is not a type-system error in the standard's sense of ill-formed; quality implementations warn. Do not ignore the warning.
- Brace initialization of a type with an `explicit` constructor still works as direct-list-initialization (`T x{arg}`) and does not work as copy-list-initialization (`T x = {arg}`) when the constructor is explicit.

## In this folder

- `examples/braces_and_bindings.cpp` aggregate-initializes a `Sample` and binds its members.
- `examples/if_init_and_nodiscard.cpp` uses the `if` initializer and returns the `[[nodiscard]]` result into a variable.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
