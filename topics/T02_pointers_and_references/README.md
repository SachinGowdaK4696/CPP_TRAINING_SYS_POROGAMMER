# T02 Pointers and references

## Outcome

You can explain what pointer arithmetic walks, how `const` binds to the pointer and to the pointee, why an array parameter decays to a pointer, and when a reference or pointer dangles. You use `nullptr` for an empty pointer and you do not invent a null reference.

## Why it matters on a system

Drivers and parsers are full of borrowed views: a pointer into a DMA buffer, a reference to a field of a frame that lives on the caller's stack, a function pointer registered as a callback. The bug is almost always lifetime, not syntax. The pointer still holds an address after the object is gone. Dereferencing it is undefined behavior, and it often still "works" until the stack slot is reused.

## The rule

A pointer value is an address, or `nullptr`. `nullptr` converts to any object pointer type and compares equal only with null pointer values. Do not use `NULL` or `0` in new code; `0` is an integer and overloads can prefer it.

Pointer arithmetic is defined for pointers into the same array (or one past the end). `p + n` moves `n` elements, not `n` bytes. Subtracting two pointers in the same array yields a `std::ptrdiff_t` count of elements. Subtracting unrelated pointers is undefined.

`const` placement:

- `const int* p` and `int const* p`: the `int` is const. You may reseat `p`.
- `int* const p`: the pointer is const. You may write `*p`.
- `const int* const p`: neither reseat nor write.

A reference is another name for an existing object. It must be bound at initialization and cannot be reseated. There is no null reference in the language. A `const` reference may bind to a temporary, and that temporary's lifetime is extended to match the reference when the reference is a local variable. A function that *returns* a `const T&` bound to its own by-value parameter or to a local does not extend anything. The temporary dies at the end of the full-expression that called the function. That return dangles.

Array-to-pointer decay: in most expressions, an array of `T` converts to `T*` pointing at the first element. The size is not part of the parameter type `void f(int a[8])`; that parameter is `int*`. The `8` is ignored. Pass a count, a pointer pair, or (from C++20) `std::span`.

A function pointer stores the address of a function with a matching type. Calling through a pointer of the wrong type is undefined. Prefer a template or `std::function` only when you actually need type erasure (T17); a raw function pointer is the right tool for a C callback with a `void*` context.

```cpp
void fill(int* begin, int* end, int value) {
  for (int* p = begin; p != end; ++p) {
    *p = value;
  }
}
```

`end` is one past the last element. You may form that address. You may not dereference it.

## Pitfalls

- Returning `int&` to a local automatic variable dangles. So does storing the address of a loop variable after the loop if that variable is the loop's own object (the range-for binding ends with the loop).
- `const int& r = *p` does not keep `*p` alive. Const-ref lifetime extension applies to temporaries, not to objects that already have a name.
- `delete` of a pointer that was not from `new`, or a second `delete`, is undefined. Ownership belongs in RAII (T07, T11). This topic is about borrowing.
- Comparing pointers from different arrays with `<` is unspecified (the standard allows it only as a total order via `std::less`, not with built-in `<` for unrelated objects). Equality with `==` on unrelated pointers is specified; ordering is not your tool for "which allocation is first".
- A reference member binds once and makes the class hard to reseat and easy to dangle if it refers into an object that moves. Prefer a pointer for a reseatable borrow, and document the lifetime.

## In this folder

- `examples/pointers_const_decay.cpp` fills an array with pointer arithmetic and sums through a decayed pointer plus a count.
- `examples/references_and_functions.cpp` mutates through a reference, calls through a function pointer, and leaves a pointer null.
- Exercises: [exercises/README.md](exercises/README.md). The dangling samples in the exercise text are not compiled.

Interview checkpoint: [interview.md](interview.md).
