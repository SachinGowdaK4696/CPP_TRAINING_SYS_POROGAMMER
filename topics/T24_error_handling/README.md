# T24 Error handling and exception safety

## Outcome

You can say what stack unwinding runs, what `noexcept` does when a throw escapes, and which of the three guarantees a function offers: basic, strong, or non-throwing. You can return `std::error_code` on a path that must not throw, and you can decide that a given layer is exception-free on purpose.

## Why it matters on a system

A driver that throws out of a destructor, a `noexcept` move that throws, and a function that updates two fields and then throws leaving one updated are the same class of bug: the error path violates an invariant. Real-time and embedded code often cannot use exceptions at all, because the unwind tables and the unbounded time are unacceptable. A lead wants the guarantee named on the mutating function, not a blanket "we use exceptions" or "we don't".

## The rule

Throwing an exception starts **stack unwinding**. Destructors of automatic objects run in reverse order of construction. If a destructor throws while another exception is unwinding, `std::terminate` is called. Destructors must not throw. Catch by reference (`const std::exception&` or a more specific type). Catching by value slices.

**`noexcept`** means a throw escaping that function calls `std::terminate`. It is part of the type for functions (a pointer to `noexcept` function is a different type in the sense that the exception specification is part of the function type). Move constructors and swaps that only shuffle pointers should be `noexcept`. `std::vector` reallocation uses the move constructor only when it is non-throwing; otherwise it copies, to preserve the strong guarantee.

The three guarantees:

- **Basic.** After the function returns or throws, invariants hold and resources are not leaked. The value may have changed.
- **Strong.** The operation completes, or the observable state is unchanged. Copy, mutate the copy, then `swap` is the usual implementation when `swap` is non-throwing.
- **Non-throwing.** The function does not throw. `noexcept` is how you publish that. A function can be non-throwing without the keyword; the keyword makes a violation terminate and tells containers they may rely on it.

```cpp
void append_pair(std::vector<int>& values, int value) {
  std::vector<int> updated = values;
  updated.push_back(value);
  updated.push_back(value);
  values.swap(updated);
}
```

If either `push_back` throws `std::bad_alloc`, `values` is unchanged. `swap` of `vector` is non-throwing.

**`std::error_code`** carries an integer and a category (`std::generic_category`, `std::system_category`, or your own). A default-constructed code is success. `std::errc` is the portable enum. The caller checks the code. No unwind runs. This is the right shape for an exception-free API. `std::system_error` is the exception that wraps an `error_code` when a boundary does throw.

Do not mix the styles in one function by throwing sometimes and returning a code sometimes for the same failure. Pick one at the boundary. You may catch at the edge of an exception-using library and translate to `error_code`.

## Pitfalls

- The strong guarantee is not free. The copy in `append_pair` allocates. On a bounded path, reject the update before mutating instead of copying the world.
- `noexcept` on a function that calls something that throws will terminate, not propagate. Do not mark a parser `noexcept` because you "do not expect bad input".
- An empty `catch (...)` that swallows and continues hides corruption. Catch what you can handle, at a layer that can restore an invariant.
- Error codes that are bare `int` with undocumented zeros get ignored. `[[nodiscard]]` and `std::error_code` make the check harder to skip.
- Exceptions crossing a `noexcept` thread function, or an `extern "C"` callback, terminate or fail to unwind through the C stack. Translate at the boundary.

## In this folder

- `examples/strong_guarantee.cpp` copies, appends, and swaps so a throw would leave the original vector alone.
- `examples/error_code_parse.cpp` rejects a non-positive scale with `std::errc::invalid_argument` and does not throw.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
