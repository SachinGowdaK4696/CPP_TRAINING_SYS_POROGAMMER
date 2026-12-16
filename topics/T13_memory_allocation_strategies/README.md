# T13 Memory allocation strategies

## Outcome

You can explain external and internal fragmentation, and you can pick a fixed pool, an arena, or `std::pmr` when the steady-state path must not call the global heap. You can say what a fixed-capacity container refuses to do.

## Why it matters on a system

A real-time loop, an ISR-side logger, and a CAN pipeline fail in the same way: an allocation that takes an unbounded time, or one that fails because the heap is fragmented even though "enough" free bytes exist. The lead question is not "do you know `new`". It is "what happens on the fifth sample when the buffer holds four".

## The rule

`new T` allocates storage and runs a constructor. `delete` runs the destructor and frees that storage. Arrays are the pair `new T[n]` and `delete[]`. `malloc` returns raw bytes and does not construct anything. `free` does not run a destructor. Mixing the pairs is undefined: `delete` on memory from `malloc`, or `free` on memory from `new`. A type with a real destructor is created with `new` (or placement new plus an explicit destructor call), not with `malloc` alone.

The global allocator (`operator new`, `malloc`) is a general free list. Whether a small `free` returns pages to the kernel is up to that allocator. RSS often stays high because the arena keeps the bytes for the next `malloc`. A large allocation may be its own `mmap`, and freeing it may `munmap`. That split is implementation-defined. T43 is the virtual-memory view of the same fact. **External fragmentation** means free memory is split into holes too small for the request. **Internal fragmentation** means a block is larger than the request and the spare bytes sit unused inside it. A long-running process that allocates many different sizes can fragment even when a monitor says memory is free.

A **pool** preallocates N objects of one size (or one type) and hands them out. Allocation is a search or a freelist pop. Free returns the object to the pool. Requests of that size do not fragment each other. A request when the pool is empty fails in a way you define: a null pointer, an error code, or a counted drop. It does not reach for the heap unless you wrote that fallback on purpose.

An **arena** (or bump allocator) hands out slices of a preallocated buffer by advancing an offset. Free of a single object is a no-op or is unsupported. The arena resets all at once when a phase ends (a frame, a request, a parse). `std::pmr::monotonic_buffer_resource` is that tool. Upstream it can fall back to the heap if the buffer is exhausted; construct it and treat exhaustion as a failure if the bound matters. In the example the buffer is large enough for three `int`s and the vector's small growth.

**`std::pmr`** (C++17) gives polymorphic allocators. A `std::pmr::vector<T>` stores an `std::pmr::polymorphic_allocator` and allocates through a `memory_resource`. Containers with the same element type and different resources are different allocation domains. This is how you write a container once and run it against a monotonic buffer, a pool resource, or the new/delete resource.

A **fixed-capacity container** does not grow. `std::array` is the standard one. A ring of N log lines, a `vector` that you `reserve` once and then refuse to grow past, or an `inplace_vector` (C++26, not in this course) are the same idea. The steady-state path does not call `new`. Startup may allocate the arena.

```cpp
bool push(int value) {
  if (size_ == kCapacity) {
    ++dropped_;
    return false;
  }
  entries_[size_++] = value;
  return true;
}
```

## Pitfalls

- A pool of fixed slots still fragments *logically* if callers leak slots. Bound the acquire with a release, preferably RAII (T07).
- `monotonic_buffer_resource` does not free individual allocations. A `pmr::vector` that reallocates abandons the old buffer until the arena resets. Growth is not free just because the arena is bounded; it can exhaust the arena faster.
- `std::pmr::vector` is not interchangeable with `std::vector` at the type level. An API that takes `std::vector<int>&` will not accept a pmr vector.
- Returning a pointer into an arena, then resetting the arena, dangles. The arena is the owner. Borrows end at reset.
- A custom allocator that is not `noexcept` on allocate will throw `std::bad_alloc` (or your error type) under the container's exception rules. On a real-time path, fail without throwing if the rest of the system is exception-free (T24).

## In this folder

- `examples/fixed_pool.cpp` hands out `int` slots from an array of 4 and reuses a released slot. No heap traffic after startup, and startup does not allocate either.
- `examples/pmr_monotonic.cpp` builds a `std::pmr::vector<int>` against a monotonic buffer.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
