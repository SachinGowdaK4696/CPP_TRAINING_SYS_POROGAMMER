# T21 Solutions

## 1. Trace

The unary right fold adds the four ints. The result is `10`. `fold_sum()` with an empty pack is ill-formed for `(values + ...)` because a unary fold needs at least one operand. `(values + ... + 0)` would return `0`. `examples/fold_and_traits.cpp` uses the non-empty form.

## 2. Fix the code

See [enable_if_double.cpp](enable_if_double.cpp). The return type is `std::enable_if_t<std::is_integral_v<T>, T>`. Substitution fails for non-integral `T`, so that candidate is dropped. For `int`, the function returns `42`. The multiplication is done in the promoted arithmetic type and cast back to `T`. For a 16-bit integral type this can truncate; the exercise's `int` value fits.

## 3. System question

`std::swap(a, b)` is a qualified call. ADL does not add `proto::swap`. The frame buffers are copied or moved by the generic swap, not exchanged by the type's own function.

The pattern is:

```cpp
using std::swap;
swap(a, b);
```

Unqualified `swap` finds `std::swap` through the using-declaration and `proto::swap` through ADL. Overload resolution prefers the specific `proto::swap` when it is a better match. This belongs in a template, not in code that already knows the type and can call `proto::swap` directly.
