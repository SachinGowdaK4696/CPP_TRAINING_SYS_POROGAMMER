# T17 Lambdas and callable objects

## Outcome

You can capture by copy or by reference and say which lifetimes that depends on. You can write a generic lambda and an init-capture that owns its state. You can store a callable in `std::function`, and you know what that type erasure costs. You can call any callable with `std::invoke`.

## Why it matters on a system

Callbacks, predicates, and deferred work are lambdas. The defect is a callback that captures a stack buffer by reference and runs after the function returns, or a `std::function` copied into a queue that allocates on a path you promised would not. A lead asks who owns the captured state when the callback fires.

## The rule

A lambda is a unique unnamed class type with a call operator. Captures become data members.

- `[=]` and `[x]` copy. The copy happens when the lambda is created, not when it is called. Later changes to the original are not seen. The copy extends the life of that value to the lambda.
- `[&]` and `[&x]` store a reference. The referred object must outlive every call. A lambda returned from a function must not hold a reference to a local.
- Init-capture, `[owned = std::move(name)]`, creates a member from an initializer. That is how a lambda owns a string, a `unique_ptr`, or any move-only object. `std::function` can store that lambda only if the lambda is copyable, which a `unique_ptr` capture is not. Move-only callables fit in a template or in C++23 `std::move_only_function`, not in C++17 `std::function`.

A **generic lambda** uses `auto` parameters. Each call instantiates the call operator. It is the concise form of a function-object template.

A **functor** is any object with `operator()`. Algorithms are templates and inline the call. `std::function<R(Args...)>` type-erases the callable. It can be empty (throwing `std::bad_function_call` if you call it), it is copyable, and it may allocate when the callable does not fit in its small buffer. That allocation and the indirect call are the cost. Use a template parameter for the hot path. Use `std::function` at a boundary where the type really must be uniform: a container of subscribers, a C++ callback stored next to a C API.

`std::bind` binds arguments and returns a callable. Prefer a lambda. Bind interacts badly with overloads and with references (`std::ref`). `std::invoke(f, args...)` calls a function, a pointer-to-member, or a functor with one syntax. It is the right tool inside generic code.

```cpp
auto reader = [owned = std::move(name)]() { return owned; };
```

The lambda's call operator is `const` unless the lambda is marked `mutable`. A `mutable` lambda may modify by-copy captures. Reference captures can be modified without `mutable` because the reference member itself is not being reseated; the referred object is.

## Pitfalls

- `std::function` that is empty is not a null function pointer you compare by habit. Check `if (call)` before calling, or let it throw if emptiness is a logic error.
- Capturing `this` by reference (the default if you use members) dangles when the callback outlives the object. C++17 does not have `[*this]` init-capture of a copy... actually C++17 has `[*this]` which copies the object. Yes, C++17 added `[*this]`. I'll mention it. `[this]` captures the pointer. The callback must not run after destruction.
- A lambda passed to a C API as a function pointer must have **no captures** (or only captures that decay, which they don't). A captureless lambda converts to a function pointer. A capturing lambda does not.
- `std::bind` of a member function stores the object by decay unless you wrap it. It is easy to bind a copy or a dangling pointer. A lambda is clearer.

## In this folder

- `examples/captures.cpp` shows a by-copy capture ignoring a later write, a by-reference capture observing one, and a generic lambda.
- `examples/function_and_invoke.cpp` stores a function pointer and then a functor in `std::function`, and calls the second with `std::invoke`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
