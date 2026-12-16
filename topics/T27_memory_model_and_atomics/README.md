# T27 C++ memory model and atomics

## Outcome

You can define a data race and say why it is undefined behavior. You can describe happens-before in terms of sequenced-before and synchronizes-with. You can choose `relaxed`, `acquire`, `release`, `acq_rel`, and `seq_cst` for a specific publication problem, and you can use `compare_exchange` without assuming a failed CAS left the expected value untouched. You know a fence is not a substitute for a pairing you cannot explain.

## Why it matters on a system

A flag written by one thread and read by another, with a payload beside it, is the bug that "works" on x86 and breaks on a weaker machine or a newer compiler. x86 store buffers already give you a strong hardware order. The C++ abstract machine does not. A lead wants the publication edge named: which atomic, which order, which non-atomic writes happen before that store. "It is atomic so it is safe" is the weak answer.

## The rule

A **data race** is two conflicting accesses (they target the same memory location, at least one is a write) that are not ordered by happens-before, and at least one is not an atomic operation. A data race is undefined behavior. Atomics exist so a conflicting access can be defined.

**Sequenced-before** is the order of evaluations in one thread. **Synchronizes-with** is an inter-thread edge, typically an acquire load that reads the value written by a release store on the same atomic (including the RMW forms). **Happens-before** is the transitive combination. If a write happens-before a read, the read sees that write or a later one, not an earlier one, and it does not race.

Memory orders on an atomic operation:

- **`memory_order_relaxed`**: the atomic read or RMW is indivisible, and that is all. It does not synchronize with other threads and does not order neighboring non-atomic accesses. A counter whose only job is a total, with `fetch_add(relaxed)`, is a valid use. A relaxed store of a flag does not publish a payload.
- **`memory_order_release`** on a store: no read or write in this thread can be reordered after the store. A later acquire that reads that value synchronizes with it.
- **`memory_order_acquire`** on a load: no read or write in this thread can be reordered before the load.
- **`memory_order_acq_rel`**: both, for a read-modify-write.
- **`memory_order_seq_cst`**: acquire plus release plus a single total order of all seq_cst operations. It is the default for `load`, `store`, and `operator++` on `std::atomic`. It is not a mutex, and it does not make a neighboring non-atomic access atomic. It is the right default when you cannot yet explain a weaker order. It is the wrong thing to delete in review without a happens-before argument.

```cpp
payload = 42;                              // sequenced before the store
ready.store(1, std::memory_order_release);
// other thread:
while (ready.load(std::memory_order_acquire) == 0) {}
seen = payload;                            // happens after the release
```

**`compare_exchange_strong(expected, desired, success, failure)`** writes `desired` if the atomic's value equals `expected`. On failure it loads the current value into `expected`. The failure order must not be `release` or `acq_rel`. `compare_exchange_weak` may fail spuriously and belongs in a retry loop. Strong is the one to use for a single attempt.

**Fences.** `std::atomic_thread_fence` orders memory operations around it according to fence rules. A fence does not publish a payload by itself. The common correct pattern is a release store or an acquire load on the atomic that the other thread actually reads. Do not add a seq_cst fence beside a data race and call it fixed.

Sanitizers and a passing test are not a proof. ThreadSanitizer catches many races and misses some. A relaxed program can be racy and still print the expected number on x86 every time you run it.

## Pitfalls

- `volatile` does not create happens-before (T33).
- Mixing a non-atomic read of `payload` with no acquire, because "the flag was atomic", is still a data race if the write of `payload` is not ordered before a release that the reader acquires.
- `memory_order_relaxed` on a pointer publish does not make the pointed-to writes visible.
- CAS loops that spin without a pause can livelock a core under contention. They are also not a lock if you never bound the retry. Lock-free progress is a T28 topic; the CAS here is one attempt.
- Destroying an atomic that another thread is still using is a race like any other lifetime bug.

## In this folder

- `examples/relaxed_counter.cpp` adds a thousand times from two threads with `fetch_add(relaxed)`. The atomic total is 2000. No other data is published.
- `examples/release_acquire.cpp` writes `payload` then release-stores `ready`. The reader acquire-loads `ready` and then reads `payload`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
