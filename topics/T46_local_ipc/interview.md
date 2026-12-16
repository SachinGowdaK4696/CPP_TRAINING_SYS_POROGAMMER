# T46 Interview

## Q1. When do you choose a pipe, shared memory, or a Unix-domain socket?

**Strong answer.** A pipe or a FIFO is a byte stream. I choose it when the volume is modest and I want the kernel to provide the buffer and the blocking. Shared memory is for a high rate where a copy per message shows up in the profile, and I then own synchronization and recovery. A Unix-domain socket is the local client/server: bidirectional, connection-oriented, able to pass credentials and file descriptors. I do not start with shared memory to avoid learning sockets. I start with the mechanism whose failure mode I can explain.

**Weak signal.** "Shared memory is always faster, so it is the default IPC."

**Follow-up.** What does a Unix-domain socket still require that a pipe also requires, because both are byte streams?

## Q2. How do you make a pthread mutex usable by two processes?

**Strong answer.** The mutex object lives in memory both processes map, usually `MAP_SHARED` from `mmap` or from `shm_open`. I set `PTHREAD_PROCESS_SHARED` on the attribute before `pthread_mutex_init`. A default mutex is private to the creating process. After initialization I `fork`, or I publish the segment to a peer that starts later. The child must not `pthread_mutex_destroy` the same object. The last process out destroys it, and only when no one is locking it.

**Weak signal.** "Put a `std::mutex` in the mapping. `fork` copies the lock."

**Follow-up.** Why is `is_always_lock_free` part of the review when the design uses `std::atomic` instead of a pthread mutex?

## Q3. The parent reads `value` from shared memory as soon as `fork` returns and sometimes still sees 0. The child does write 42. What is missing?

**Strong answer.** `fork` returning in the parent does not mean the child has stored 42. I need a publication: the child writes `value`, then release-stores a flag, and the parent acquire-loads that flag before it reads `value`. `waitpid` also synchronizes with the child's death, so a read after a successful `waitpid` sees the child's writes too. A read in between, with no atomic and no wait, is a data race on a non-atomic `int` if the child is still running. I wait for the flag.

**Weak signal.** "Shared memory is coherent, so the parent sees the store immediately."

**Follow-up.** Why is a relaxed store of the flag not enough?

## Q4. A robust mutex returns `EOWNERDEAD`. Is the ring buffer consistent?

**Strong answer.** No. The owner died holding the lock, which means it may have died between two stores that together were one update. The mutex only tells me I am the new owner of a possibly broken invariant. I validate the header, the indexes, and the slot I was about to use. If I can repair, I call `pthread_mutex_consistent` and unlock. If I cannot, I mark the segment dead and refuse to produce further frames. I do not clear `EOWNERDEAD` and pop the next slot.

**Weak signal.** "`EOWNERDEAD` means the lock is free and the data is fine."

**Follow-up.** What extra field lets a later process tell a half-written slot from a published one?

## Q5. Both processes can crash. What do you require in the shared-memory layout before you ship it?

**Strong answer.** A version and a size at a fixed offset, so an old process does not interpret a new layout. A sequence or a generation on each slot so a torn write is detectable. A documented full/empty rule. A bound, with an explicit drop or block policy. Initialization that is safe if both sides start together: one creator, or a ready flag published last. Permissions that are not world-writable. I also require a test where the producer is killed mid-update and the consumer either repairs or resets. The mutex alone is not that test.

**Weak signal.** "Name the segment and map it. Atomics make crashes safe."

**Follow-up.** Why is a lock-free ring across processes a later optimization, not the first patch?

## Q6. A POSIX message queue is "bounded by the kernel". Why is that not the end of the backpressure design?

**Strong answer.** The kernel bound is a hard failure: `mq_send` returns `EAGAIN` or blocks, depending on `O_NONBLOCK`. I still choose what the producer does. Blocking couples the producer to a slow consumer and can stall a real-time thread. Dropping needs a counter and a severity rule, the same rule as the capstone queue. I also set the message size so a frame fits in one message. A queue that silently blocks the CAN thread is a priority inversion I introduced with an API default.

**Weak signal.** "The kernel queue cannot fill, so `mq_send` always succeeds."

**Follow-up.** How do you notice the drop in production if you chose the nonblocking path?
