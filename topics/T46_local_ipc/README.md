# T46 Local IPC

## Outcome

You can pick a pipe, a FIFO, shared memory, a message queue, or a Unix-domain socket for a local producer and consumer. You can publish one integer from a child to a parent with a release store in shared memory, and you can put a `pthread` mutex in that memory with `PTHREAD_PROCESS_SHARED`. You can say what a robust mutex does not restore.

## Why it matters on a system

A pipe copies every byte through the kernel. Shared memory avoids that copy and then fails in production because the two processes disagree about who owns a slot, or because one side crashed in the middle of an update. A lead wants the copy, the bound, the crash story, and the permissions in the same design.

## The rule

| Mechanism | What it is good at | What you still have to design |
| --- | --- | --- |
| Anonymous pipe | A byte stream to a child you forked | One direction unless you open two. Lifetime is the descriptors |
| FIFO | The same stream between unrelated processes | Path, permissions, and who unlinks it |
| POSIX shared memory | A shared buffer without a copy per message | Synchronization, layout version, crash recovery |
| POSIX message queue | Datagrams with a kernel-enforced max | The queue bound, message size, and notification |
| Unix-domain socket | Bidirectional local RPC, credentials, and passing fds | Connection setup and a framing protocol |
| TCP socket | The same byte stream across a host or a network | T47. More failure modes than a local socket |

`socketpair` creates a connected pair of Unix-domain sockets in one process. It is the smallest way to exercise the byte stream. A filesystem path or an abstract address is how an unrelated process connects.

A shared-memory ring is a fixed array plus indexes. For one producer and one consumer, the producer writes the slot, then publishes the index with a release store. The consumer acquire-loads the index, then reads the slot. `std::atomic<int>::is_always_lock_free` must be true. An atomic that secretly locks inside libstdc++ uses a lock that is not in the shared mapping, so the other process does not see it. Do not assume every platform's `std::atomic` is process-safe just because it compiles.

A `pthread` mutex in shared memory must be initialized with `PTHREAD_PROCESS_SHARED`. A normal `pthread_mutex_t` is process-private. After `fork`, a process-shared mutex in a `MAP_SHARED` mapping is visible to the child. A **robust** mutex reports `EOWNERDEAD` when the owner died while holding it. The next locker must repair the protected bytes and then call `pthread_mutex_consistent`. The mutex does not roll back a half-updated structure. If you cannot repair, unlock and treat the segment as corrupt.

Production shared memory also needs a version word, alignment, a rule for full versus empty, a backpressure policy when the ring is full, permissions on the `shm_open` object, and a story for both processes starting in either order.

## Pitfalls

- Using `std::mutex` in a `MAP_SHARED` page. It is not specified to be process-shared.
- Publishing the index with a relaxed store and then reading the payload from the other process. The payload write can be invisible (T27).
- Treating `EOWNERDEAD` as "lock succeeded, continue". The data may be half updated.
- A FIFO no one `unlink`s, left in `/tmp` with the wrong mode.

## In this folder

Built only on Linux.

- `examples/unix_socket.cpp` sends three bytes across a `socketpair`.
- `examples/shared_publish.cpp` `fork`s, and the child release-stores a flag after writing 42 into a shared mapping.
- `examples/process_mutex.cpp` uses a process-shared pthread mutex around that update.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
