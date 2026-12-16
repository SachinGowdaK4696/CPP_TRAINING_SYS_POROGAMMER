# T28 Solutions

## 1. Trace

Usable capacity is 7. The eighth `try_push` sees `next == head` and returns false. Empty is `head == tail`. `examples/spsc_ring.cpp` never relies on storing 8 values at once; the producer spins when the ring is full while the consumer catches up. Only one producer and one consumer call the ring.

## 2. Fix the code

See [bounded_drop_queue.cpp](bounded_drop_queue.cpp). Slots live in the queue object. `push` and `pop` take the same mutex. The third push finds `size_ == 2`, increments `dropped_`, and does not move the tail. `pop` returns slot 0, which holds 1. The mutex makes the queue correct for more than one producer later. The single-threaded `main` checks the bound, not the scheduling.

## 3. System question

ABA: a popper reads head pointer P, the node is popped and pushed back onto the free list, and a producer reuses that same address for a new frame. The popper's CAS expected P and the stack head is P again, so the CAS succeeds and the stack loses the frames that were linked after the reuse. Seq_cst does not stop the reuse.

I start from the bounded mutex queue because the capacity, the drop counter, and the lock are visible, and any number of producers can share it. I move to a lock-free stack only when one is required by measurement, the number of producers is known, and reclamation (a generation tag, hazard pointers, or epochs) is part of the same review. A free list that hands a node out immediately is the ABA bug, not an implementation detail.
