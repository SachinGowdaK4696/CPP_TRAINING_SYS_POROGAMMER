# T02 Solutions

## 1. Trace

`bump` writes through `p`, then `bump_ref` writes through the reference. `a` is `3`.

- `p` can be reseated and can write `a`.
- `fixed` is `int* const`: it cannot be reseated, and it can write `a`.
- `view` is `const int*`: it can be reseated, and it cannot write `a`.

`view` pointing at `a` does not make `a` const. It only blocks writes through that pointer.

## 2. Fix the code

See [borrow_without_dangling.cpp](borrow_without_dangling.cpp).

- `append_unit` takes `std::string&` and mutates the caller's object. Nothing is returned by reference.
- `larger` takes `const int&` so the returned reference names `primary` or `backup`, both of which outlive `chosen`.
- The idle pointer is `nullptr`. The solution does not dereference it.

Returning `const int&` from a by-value parameter would dangle even though the parameter is const. Const does not extend the parameter's life past the function.

## 3. System question

The borrow is valid only while `Job`'s lifetime covers every possible callback. If the waiting thread is inside the function that owns `Job`, and the callback is joined before that function returns, the stack address is still the object. If that function returns first, `Job` is destroyed and the callback's `void*` dangles. That is undefined behavior even if the memory still holds the old bytes.

The API comment should say: the context pointer is borrowed; the caller keeps it alive until unregister returns and no callback is running. Better, the register API takes a lifetime the type system can see (the wait happens in the same scope, or the job is owned by a `unique_ptr` stored in the registry). A comment alone is the minimum review demand, not the best fix.
