# T28 Interview

## Q1. What is the difference between lock-free and wait-free?

**Strong answer.** Lock-free means some thread completes its operation in a finite number of steps if some thread keeps running. An individual call may retry. Wait-free means every call completes in a finite number of its own steps, whether or not other threads are scheduled. A mutex is neither: a preempted owner stalls every waiter. `try_push` on the SPSC ring is wait-free because it returns full or success without a retry loop. A caller that spins until success gave the wait-free property away.

**Weak signal.** "Lock-free means there is no mutex, so it is wait-free and faster."

**Follow-up.** Is a CAS loop on a stack wait-free?

## Q2. Why does this SPSC ring leave one slot empty?

**Strong answer.** Head and tail are indexes modulo N. If every slot can be full, `head == tail` would mean both empty and full. Reserving one slot makes `next == head` mean full and `head == tail` mean empty. Usable capacity is N - 1. A counter of occupied slots is the other design, and it needs its own atomic update. I do not "fix" the wasted slot by letting the producer write when `next == head`.

**Weak signal.** "The extra slot is padding for the cache line."

**Follow-up.** What breaks if a second producer calls `try_push`?

## Q3. What is ABA, and why does `memory_order_seq_cst` not fix it?

**Strong answer.** A CAS expects a pointer value, and that bit pattern is equal to the current value, but the node was popped, freed, and reused. The CAS succeeds and links a stale view of the node. Seq_cst gives a total order of atomic operations. It does not extend object lifetime and it does not add a generation tag. The fixes are a versioned pointer, hazard pointers, or epochs so storage is not reused while a thread can still CAS the old address. A mutex queue that never exposes a freed node to a CAS does not have this bug.

**Weak signal.** "ABA is a data race on a non-atomic. Atomics remove it."

**Follow-up.** Does the SPSC ring in this topic have that ABA shape?

## Q4. Two threads lock `a` then `b` and `b` then `a`. Is that a data race?

**Strong answer.** No. It is a deadlock: each waits for a mutex the other holds. The accesses never proceed, so you do not get a racy interleaving; you get no progress. `std::scoped_lock` on both mutexes at every site, or a single mutex, removes the cycle. I still look for a data race on any object those mutexes were supposed to guard and that someone touches without them. Deadlock and data race are both review defects, and they are not the same defect.

**Weak signal.** "Deadlock is undefined behavior, like a race."

**Follow-up.** Can a lock-free CAS loop fail to terminate without deadlocking?

## Q5. You are reviewing a producer-consumer path for CAN frames. The author wants the SPSC ring from this topic. What do you ask before you accept it?

**Strong answer.** I ask whether there is exactly one producer thread and one consumer thread for the life of the ring. I ask the bound and what happens when it is full: drop and count, or block. I ask whether `try_push` is allowed to spin on the real-time thread. If any answer is "more than one producer" or "we might add a logger thread later", I want the mutex bounded queue instead. I also want the drop counter readable without a data race, and a test that fills the ring. I do not accept the ring because it is lock-free vocabulary.

**Weak signal.** "Lock-free is the requirement for a CAN driver, so the ring is mandatory."

**Follow-up.** Where do the release and acquire operations sit relative to the slot write and the slot read?

## Q6. Two counters sit next to each other in a struct and two cores increment them. The totals are correct and the profile shows the line bouncing. What do you change, and what do you not change?

**Strong answer.** I separate the atomics onto different cache lines with `alignas(64)` or by keeping them in different structures the cores already own. That removes false sharing. I do not change `relaxed` to `seq_cst` to fix a performance problem, and I do not remove the atomics because the totals happened to be correct. If the counters are only statistics, relaxed stays. Alignment does not create happens-before for any other object.

**Weak signal.** "Put both counters under one mutex to improve locality." That can be right for a cold path and wrong for two hot unrelated counters.

**Follow-up.** How would you confirm the line split without a microbenchmark you cannot reproduce?
