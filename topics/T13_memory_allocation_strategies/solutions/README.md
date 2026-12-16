# T13 Solutions

## 1. Trace

The fifth `acquire` returns `nullptr` (or an error) and does not call the global allocator. A drop or failure counter increments so the empty pool is visible. `examples/fixed_pool.cpp` shows the other half of the contract: `release` makes a slot reusable, and the next `acquire` can hand that same address out again.

## 2. Fix the code

See [bounded_log.cpp](bounded_log.cpp). Storage is `int entries_[4]`. `push` writes at `size_` only when `size_ < 4`. Otherwise it increments `dropped_` and returns false. The first four values are kept, so index 3 is `3`, and the two extra pushes are the drop count.

## 3. System question

Resetting the arena reclaims the vector's buffer while the session still holds the vector. The next use is a use-after-lifetime of those bytes. `pmr::vector` does not allocate from the heap just because the arena was reset; it still believes its pointers are valid.

Keep two resources. The monotonic arena owns scratch space for the current frame and nothing stores those pointers past reset. The session stores bytes it must keep in an owner that lives as long as the session: a fixed-capacity buffer inside the session, a pool slot acquired for the session lifetime, or a normal `std::vector` allocated once when the session starts. Copy the bytes you need out of the arena before reset, and bound that copy.
