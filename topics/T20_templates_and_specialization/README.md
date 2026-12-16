# T20 Templates and specialization

## Outcome

You can write a function template, a class template, an alias template, and a variable template. You can specialize a template when one type needs different behavior. You can use a non-type parameter for a bound that is part of the type. You can rely on class template argument deduction (CTAD) when the constructors make the arguments obvious.

## Why it matters on a system

A ring of N samples, a clamp to a limit, and a parser for two integer widths are templates, not copies of the same function. The defects are a full specialization that changes the contract, a non-type parameter that silently overflows, and CTAD that deduces a type you did not mean (`std::vector v{1, 2}` is fine; a wrapper with too many constructors is not). Leads ask whether the bound is in the type or only in a runtime check.

## The rule

A template is a pattern. The compiler instantiates it when it is used. A **function template** deduces arguments from the call when it can. If two arguments must be the same type, `larger(1, 2.0)` fails deduction rather than narrowing. Say the type explicitly when deduction should not guess: `larger<double>(1, 2.0)`.

A **class template** names the types (and non-type parameters) on the class. Members are instantiated when used. A **member function of a class template** is not a function template unless it has its own parameter list.

An **alias template** is a `using` that still takes parameters: `template <std::size_t N> using IntRing = Ring<int, N>;`. It is not a new type. It is another name for the instantiation.

A **variable template** (C++14) is a parameterized variable, often `constexpr`: `template <int N> constexpr int kSquares = N * N;`. Type traits are the standard's variable templates: `std::is_integral_v<T>`.

**Non-type parameters** in C++17 are integers, enumerations, pointers, references, and `std::nullptr_t`, with restrictions. `Ring<int, 8>` is a different type from `Ring<int, 16>`. The bound participates in overload resolution and in `sizeof`. C++20 relaxes non-type parameters to floating point and some class types. This course stays with integers and `std::size_t`.

**Specialization.** A full specialization supplies the body for one exact set of arguments: `template <> const char* larger<const char*>(...)`. It must be declared before use in that TU, and it must match the primary template's signature. Partial specialization exists for class templates, not for function templates. Function templates overload instead. A specialization is not an overload you can find later in another header and expect the linker to pick. The ODR applies: every TU must see the same specialization.

**CTAD** (C++17) deduces class template arguments from constructors. `std::pair names{1, 2};` deduces `pair<int, int>`. Deduction guides (`template <...> Pair(...) -> Pair<...>;`) fix cases the implicit guides get wrong. Prefer CTAD when it reads as construction. Write the arguments when a reader would have to instantiate the guides in their head.

```cpp
template <typename T, int Limit>
struct Clamp {
  T value;
  explicit Clamp(T input) : value(input < Limit ? input : T{Limit}) {}
};
```

## Pitfalls

- Specializing `larger` for `const char*` compares addresses or the first character, not strings. A specialization that surprises callers is worse than a differently named function. The example compares the first character on purpose and is not a string max.
- `T{Limit}` requires that `Limit` convert to `T` without narrowing when braces are used. A `Limit` that does not fit `T` is ill-formed or a bad clamp. Pick the types so the bound fits.
- Putting a template definition only in a `.cpp` and calling it from another TU fails to link unless you instantiate it explicitly. Headers hold template definitions, with the ODR exception for identical definitions.
- CTAD does not look at later assignments. `std::optional opt = 1;` works from the constructor. A factory that returns a different type needs a guide or an explicit template argument.
- Two-phase lookup: names that do not depend on template parameters are bound at the template's definition. Dependent names are bound at instantiation. A missing `typename` before a dependent type is a compile error. ADL still applies at instantiation (T21).

## In this folder

- `examples/templates_and_ctad.cpp` deduces `larger` for `int`, specializes it for `const char*`, clamps with a non-type limit, and uses CTAD for `std::pair`.
- `examples/variable_template.cpp` is a `constexpr` variable template checked with `static_assert`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
