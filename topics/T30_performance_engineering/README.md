# T30 Performance engineering

## Outcome

You can separate latency from throughput, name cache locality and false sharing as layout problems, and compare an array of structures with a structure of arrays without treating one timing run as a law. You can see allocation on a hot path, and you can say what a zero-copy boundary actually requires. You measure with `std::chrono` only as a first cut and you know a profiler is the tool that says where the time went.

## Why it matters on a system

A 1 ms control loop that allocates, and a logging path that copies a 1500-byte frame twice, fail their deadlines while the algorithm looks linear on paper. A lead asks what you measured, on which build, and which invariant you refused to give up for the speed. "It should be faster" is not a review.

## The rule

**Latency** is the time for one item to finish. **Throughput** is how many items finish per second. A batching design can raise throughput and worsen latency. A real-time loop usually has a latency budget. A file importer usually has a throughput budget. Say which one the change serves.

**Cache locality.** The CPU moves memory in cache lines (64 bytes on this host). Scanning `value` fields that are interleaved with cold `flags` fields pulls those flags into cache. A **structure of arrays** keeps the hot field packed. An **array of structures** keeps one object's fields together, which wins when the code uses most fields of one object before moving on. Neither is universally faster. The example sums one field and prints both durations. The pass condition is that the sums match, not that one clock is smaller. A single run is noisy.

**SIMD** (single instruction, multiple data) is how the compiler, or an intrinsic, operates on several lanes at once. Contiguous arithmetic is what makes that possible. A linked list of samples does not. You do not need to write intrinsics to leave the door open: keep data contiguous and the loop obvious. Profile before you reach for `immintrin.h`.

**Allocation.** `operator new` takes a lock in the typical allocator, may ask the kernel for pages, and is unbounded in time. A hot path that constructs a `vector` per sample pays that cost even when the vector holds one int. `reserve` once, or a fixed buffer, moves the allocation to startup. The example that allocates per iteration exists so you can time it. The solution does not allocate in a loop that already knows the bound.

**Zero-copy** means the consumer reads the producer's buffer without a memcpy. It requires a lifetime contract: the consumer finishes before the producer reuses the buffer, or the buffer is refcounted, or the consumer is given ownership. A `string_view` into a reused frame is the dangling form of a zero-copy attempt (T19). Copying is the correct design when the lifetime is unclear.

**Measurement.** Report throughput and a latency percentile (`p50`, `p95`, `p99`), not only an average. An average hides the tail a deadline cares about. `std::chrono::steady_clock` is monotonic and fine for a coarse check. It is not a profiler. `perf`, a sampling profiler, or a tracing tool tells you which function and which cache miss. Compile the thing you will ship (`-O2` or `-O3`, and the same LTO flag). A `-O0` debug build measures the compiler's lack of optimization. This course's CMake targets do not force `-O2`, so the printed microseconds are a teaching output, not a benchmark claim.

## Pitfalls

- Optimizing a cold path because a microbenchmark was easy to write.
- Comparing AoS and SoA without the same optimization level, or declaring a winner from one run.
- "Zero-copy" that shares a buffer across threads with no happens-before edge. That is a data race (T27).
- SIMD code that ignores remainder elements and alignment. The scalar cleanup is part of the algorithm.
- A profiler run on a machine under thermal throttling or with a debugger attached. Note the conditions.

## In this folder

- `examples/aos_soa.cpp` sums one field from an array of `Sample` and from a packed `vector<int>`. It prints both durations.
- `examples/allocation_cost.cpp` builds a one-element `vector` inside a loop so the allocator is on the timed path.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
