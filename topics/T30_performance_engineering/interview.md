# T30 Interview

## Q1. What is the difference between latency and throughput?

**Strong answer.** Latency is the delay for one item. Throughput is items per unit time. A design can improve one and hurt the other: batching ten frames raises throughput and adds queueing delay. I ask which budget the path has before I change a buffer size. A 1 ms control loop is a latency budget. A log compressor is usually a throughput budget.

**Weak signal.** "Faster means both get better."

**Follow-up.** Why can a larger queue increase throughput and miss a deadline?

## Q2. When does a structure of arrays beat an array of structures?

**Strong answer.** When the hot loop touches one or two fields of many objects, so packing those fields uses the cache line for data the loop actually reads. An array of structures wins when the code uses most fields of one object together. I measure both on the real access pattern at the optimization level I will ship. I do not rearrange a protocol struct that is an ABI or a wire image just because a sum loop looked slower.

**Weak signal.** "SoA is always more cache friendly."

**Follow-up.** What does SIMD need from the layout that a linked list does not provide?

## Q3. A timed loop constructs `std::vector<int> sample{i}` and adds `sample[0]`. What are you measuring?

**Strong answer.** I am measuring allocator traffic and the construction of a container, not the add. The vector allocates (or at least goes through the allocator path) once per iteration. The fix on a hot path is a stack `int`, or one vector reserved before the loop. I also refuse to quote the microsecond count from an `-O0` build as the product's cost. `examples/allocation_cost.cpp` is this measurement. The sums are the correctness check.

**Weak signal.** "The vector is one element, so the allocator is not involved."

**Follow-up.** Where is `reserve` allowed to run?

## Q4. What do you require before calling a path zero-copy?

**Strong answer.** The consumer reads the producer's bytes, and there is a written lifetime: the consumer finishes before reuse, or ownership is transferred, or a refcount keeps the buffer alive. Across threads, the handoff is a happens-before edge, not a shared pointer with no synchronization on the bytes. If any of that is unclear, I copy. A copy of a 64-byte frame is cheaper than a use-after-free that happens to pass a benchmark.

**Weak signal.** "Returning string_view is zero-copy, so it is the optimization."

**Follow-up.** How do you test that the producer does not reuse the buffer early?

## Q5. You are reviewing a change that dropped a 1 ms loop from 800 µs to 200 µs in a microbenchmark on one laptop. What do you ask?

**Strong answer.** I ask for the optimization flags, whether the data was hot in cache, whether the benchmark is the real loop or a stand-in, and what the tail latency is, not only the mean. I ask which profiler samples moved. I ask what was given up: a bounds check, a copy that used to isolate lifetimes, a lock. A four-times win on a laptop at `-O3` with the data in L1 is a clue, not a ship decision. I want the check rerun on the target or on a quiet machine, and I want a test that the result is still correct.

**Weak signal.** "Four times is enough. Ship it."

**Follow-up.** Why is `steady_clock` not a profiler?

## Q6. False sharing shows up in a profile as cache misses on two cores that update different counters. How is that different from a capacity miss in a large AoS scan?

**Strong answer.** False sharing is a coherence cost: the line is hot in another core's cache because an unrelated atomic sits on it, and every write invalidates it. Splitting the lines with alignment fixes that (T28). A capacity miss on a large structure scan is the working set not fitting in cache. The fix is less data per iteration, a tighter loop, or blocking the loop so a chunk fits. Alignment of two counters does not shrink a 100 MB scan. I want the profile to say which one I have before I rearrange structures.

**Weak signal.** "Both are cache misses, so the fix is the same: SoA."

**Follow-up.** What build flags make a microbenchmark lie?
