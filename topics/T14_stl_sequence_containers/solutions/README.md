# T14 Solutions

## 1. Trace

After `reserve(2)`, the first two `push_back` calls do not reallocate. `p` still points at the first element, whose value is `1`. A third `push_back` grows the buffer, invalidates `p`, and using `p` is undefined. `examples/vector_reserve.cpp` stays inside the reserved capacity on purpose.

## 2. Fix the code

See [bounded_emplace.cpp](bounded_emplace.cpp). `reserve(count)` makes the subsequent `emplace_back` calls stay within capacity. Each element is constructed in place as `Reading{index, value}`. The returned vector has size 3, and index 2 holds 7.

## 3. System question

In one thread, `deque::push_back` does not invalidate references or pointers to existing elements. `current` still refers to the old front after a push, until something erases that element. `pop_front` invalidates the pointer to the popped element. Iterators are a different story: `push_back` invalidates deque iterators even when references survive. I would not store an iterator across the push. I might store a pointer only with that single-threaded rule written down.

Nothing in the container makes that pointer safe across threads. A concurrent `push_back` or `pop_front` racing with the read is a data race. The queue needs a mutex (T25) or a structure built for one producer and one consumer (T28). The invalidation rule is not a concurrency rule.
