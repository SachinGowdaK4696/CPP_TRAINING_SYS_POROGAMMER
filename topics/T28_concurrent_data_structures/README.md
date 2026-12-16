# T28 Concurrent data structures

## Outcome

You can implement a bounded mutex queue that counts drops, and a single-producer single-consumer ring whose indexes are atomics with release and acquire. You can distinguish lock-free from wait-free, describe the ABA problem, and place hot atomics on separate cache lines to avoid false sharing. You can say when the mutex queue is the one you should ship.

## Why it matters on a system

A sensor pipeline and a CAN driver need a place to put a frame without allocating and without waiting forever. An unbounded `std::queue` plus a mutex is correct and can grow without limit. A hand-rolled lock-free queue copied from a blog is often wrong under the memory model, wrong under ABA, or wrong as soon as a second producer appears. A lead wants the bound, the number of producers, the number of consumers, and the progress guarantee in one sentence.

## The rule

**Mutex bounded queue.** One mutex guards head, tail, size, and the slots. `push` under the lock either writes a slot or increments a drop counter. `pop` under the lock either reads a slot or reports empty. This is blocking in the sense that a thread that holds the lock delays the other. It is simple, and it is correct for any number of producers and consumers. Prefer it until a measurement says the lock is the problem and the topology is fixed.

**SPSC ring.** Exactly one producer calls `try_push`. Exactly one consumer calls `try_pop`. Indexes are atomics. The producer loads its own tail with `relaxed` (nobody else writes it), loads the consumer's head with `acquire`, writes the slot, then release-stores the tail. The consumer loads its own head with `relaxed`, acquire-loads the tail, reads the slot, then release-stores the head. The release/acquire pairs publish the slot data. With power-of-two capacity and indexes kept modulo N, one slot is left empty so full and empty are different (`next == head` means full, `head == tail` means empty). Usable capacity is N - 1.

`try_push` and `try_pop` finish in a bounded number of steps. They are **wait-free** operations: each call returns, and it either transferred a value or reported full or empty. A caller that spins `while (!try_push)` is not wait-free. **Lock-free** means the system as a whole makes progress if some thread keeps running, but an individual call may retry. A CAS loop on a shared stack is the usual lock-free, not wait-free, structure. A mutex is neither: the thread that holds it can be preempted and every waiter stalls.

**ABA.** A CAS succeeds because the bits match, but the object those bits referred to was freed and reallocated. The stack pointer looks unchanged and the structure is not. Fixes are a generation count in a wide CAS, hazard pointers, or epoch reclamation so a node is not reused while a thread still holds the old pointer. The SPSC ring does not CAS a pointer to a node, so it does not have this ABA shape. A Treiber stack does.

**Deadlock** is a cycle of waits. Two mutexes taken in opposite orders are enough. `std::scoped_lock` on every site, or one mutex, removes that cycle. A lock-free structure can still livelock if every CAS fails forever under contention. That is not a deadlock, and it is still a failure to finish.

**False sharing.** Two atomics on the same cache line make unrelated cores invalidate that line on every write. `alignas(64)` puts the SPSC head and tail, or two independent counters, on separate lines. The program stays correct without the alignment. It just bounces the line. Alignment is not a substitute for the memory order.

```cpp
if (next == head_.load(std::memory_order_acquire)) {
  return false;  // full
}
slots_[tail] = value;
tail_.store(next, std::memory_order_release);
```

## Pitfalls

- Using the SPSC ring from two producers is a data race on `tail_` and on the slot. The type system will not stop you. Name the threads at the call site.
- `try_push` that spins on the real-time path misses its deadline when the consumer stalls. Count drops instead of spinning, or size the ring for the worst gap.
- A "lock-free" queue that calls `new` when full is not bounded and is not lock-free on the allocator.
- Forgetting the empty slot in this index scheme makes full and empty indistinguishable. You will overwrite a slot the consumer has not read.
- ABA is not fixed by `memory_order_seq_cst`. Seq_cst orders atomic operations. It does not keep a freed node alive.

## In this folder

- `examples/spsc_ring.cpp` moves 1000 integers from one producer thread to the main consumer and checks the sum.
- `examples/false_sharing_layout.cpp` increments two `alignas(64)` atomics from two threads. The check is the totals, not a cycle count.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
