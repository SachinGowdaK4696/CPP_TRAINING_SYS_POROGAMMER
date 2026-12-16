# T13 Interview

## Q1. What is external fragmentation, and what does a fixed-size pool change about it?

**Strong answer.** External fragmentation is free space broken into holes that are individually too small for a request, even if the total free bytes would be enough. A pool of identical slots does not split those slots into smaller pieces, so allocations of that one size either take a whole slot or fail. It does not help requests of a different size. An arena that only bumps a pointer also avoids a free-list of mixed holes until you reset it.

**Weak signal.** "Fragmentation means the heap is full."

**Follow-up.** What is internal fragmentation in a pool slot that is larger than the object?

## Q2. What is the steady-state allocation contract of a monotonic arena?

**Strong answer.** Allocation advances an offset in a preallocated buffer and does not return memory to the operating system per object. Individual `deallocate` calls are ignored or recorded only for debug. The memory comes back when the arena is destroyed or explicitly released. That matches a phase: parse this frame, build this response, then reset. It is the wrong tool if object lifetimes are interleaved and long.

**Weak signal.** "It is just a faster malloc and free works as usual."

**Follow-up.** What happens in `std::pmr::monotonic_buffer_resource` if the initial buffer is too small and an upstream resource exists?

## Q3. A `std::vector<int>` is `reserve`d to 64 at startup and the real-time loop only `push_back`s. Is the loop allocation-free?

**Strong answer.** Only while `size() < capacity()`. The 65th `push_back` allocates, moves or copies, and frees the old buffer. If the bound is part of the design, the loop must check `size() == capacity()` and drop or reject, or it must use a fixed array. `reserve` is a startup action, not a permanent ceiling, unless your code treats it as one. I want the failure path tested.

**Weak signal.** "reserve means it can never allocate again."

**Follow-up.** Does `std::array` have this failure mode?

## Q4. Why is a `std::pmr::vector<int>` a different type from `std::vector<int>`?

**Strong answer.** The pmr vector uses `std::pmr::polymorphic_allocator<int>`, which carries a pointer to a `memory_resource`. The element type matches and the allocator type does not, so the container types are different and do not implicitly convert. That is useful: an interface can require the pmr vector when it must allocate from a caller-supplied arena. It is a footgun if a helper takes `const std::vector<int>&` and the caller is forced to copy out of the arena.

**Weak signal.** "pmr is a namespace alias of the same vector."

**Follow-up.** Where does the resource pointer live, and what must outlive the vector?

## Q5. You are reviewing a logger used from a 1 ms control loop. It builds a `std::string` per line. What do you ask for?

**Strong answer.** I ask for a bound: a fixed character buffer or a pool of fixed-size messages, a drop counter when the pool is empty, and no heap traffic on the success path after startup. Formatting into a stack buffer of N bytes with a truncated-or-drop policy is acceptable. I want the drop count readable from a slower thread without a data race. I do not accept "strings are small so the allocator is fast" on a deadline without a measurement, and a measurement on an empty heap is not the fragmented heap at hour 12.

**Weak signal.** "I'll switch to make_shared and it will be one allocation."

**Follow-up.** How do you test the full-pool path?

## Q6. A pool returns raw pointers and the reviewer wants `unique_ptr` with a deleter that calls `release`. What do you accept, and what do you still require?

**Strong answer.** I accept the `unique_ptr` if the deleter returns the slot to the same pool and is safe on a null pointer, and if the pool outlives every pointer. That is RAII for a fixed resource. I still require a failure mode when `acquire` finds no slot, a rule for double release, and no hidden fallback to `new`. The deleter must not throw. If the pool is moved or reset while pointers exist, those pointers dangle; the type should make that hard, usually by not letting the pool move.

**Weak signal.** "unique_ptr means it is a heap object."

**Follow-up.** How does this interact with an arena reset at the end of a frame?
