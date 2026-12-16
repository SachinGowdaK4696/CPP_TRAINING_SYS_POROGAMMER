# T25 Threads and synchronization

## Outcome

You can start a thread and join it, and you can say why `detach` is a lifetime bug unless the thread truly outlives every object it touches. You can protect shared data with a mutex, choose `lock_guard`, `unique_lock`, or `scoped_lock`, and wait with a condition variable without a lost wakeup. You know when `shared_mutex` fits a read-mostly structure.

## Why it matters on a system

Two threads updating a counter or a queue without a happens-before edge is a data race, which is undefined behavior, not a "rare torn read". The other failure is a lock taken in two orders so each thread waits for the other, or a condition variable that waits without a predicate and misses the notify. A lead wants the mutex and the data it guards named together, and every thread joined on the shutdown path.

## The rule

`std::thread` starts a function on a new thread. If the `thread` object is destroyed while still joinable, `std::terminate` runs. **Join** waits. **Detach** separates the thread from the object; the thread keeps running with no handle. Detach is acceptable only when the thread owns everything it uses and the process is allowed to exit out from under it. Prefer join, usually from a destructor (RAII) so an exception still waits.

A **mutex** is the mutual-exclusion edge. Every access to the guarded data takes the same mutex. `std::lock_guard` locks in the constructor and unlocks in the destructor. It is not movable. `std::unique_lock` is movable and can defer the lock or unlock early, which is what `condition_variable::wait` needs: it unlocks while waiting and relocks before returning. `std::scoped_lock` locks one or more mutexes and unlocks them in reverse, using a deadlock-avoidance algorithm when there is more than one. Prefer it to locking two mutexes by hand.

`std::shared_mutex` allows either one exclusive lock (`std::unique_lock` / `std::lock_guard`) or multiple shared locks (`std::shared_lock`). Use it when reads dominate and the critical section is large enough that the shared mutex's extra cost is smaller than serializing the readers. It does not make a read of a non-atomic structure safe without the shared lock.

A **condition variable** waits for a predicate. The pattern is a mutex, a state variable, and a predicate checked in a loop (the `wait` overload that takes a predicate does that loop):

```cpp
std::unique_lock<std::mutex> lock(mutex);
cv.wait(lock, [&] { return ready; });
```

The notifier sets the state while holding the mutex, releases it, then `notify_one` or `notify_all`. The predicate handles both a notify that arrived early and a spurious wakeup. Waiting without a predicate loses the wakeup that happened before `wait`.

A **mutex** has an owner. It is how you protect data. A **counting semaphore** has no owner. It counts permits, which fits "N buffers are free" and does not fit "this structure is consistent". A binary semaphore used as a lock hides who holds it and is a common source of unlock-from-the-wrong-thread bugs. A **spinlock** stays on the CPU and rereads a flag. It is only a candidate for a critical section of a few instructions where sleeping would cost more than spinning, and it wastes a core under contention. On Linux the usual sleeping mutex is built on a **futex**: the uncontended lock and unlock stay in user space, and the kernel is entered only to sleep or to wake a waiter. `std::mutex` is that tool. Do not hand-roll a spinlock around I/O.

Deadlock of the lock-order kind needs mutual exclusion, hold-and-wait, no preemption of the lock, and a cycle. `std::scoped_lock`, or one documented order, removes the cycle. Livelock is the related failure where threads keep retrying and never finish. Starvation is one thread repeatedly losing. Those are progress bugs, not data races.

## Pitfalls

- A data race is not fixed by `volatile`. `volatile` is for memory-mapped I/O (T33), not for threads.
- Holding a lock across a callback, I/O, or a nested lock in the opposite order deadlocks. Do the slow work outside the lock, then take the lock only to publish.
- `lock_guard` cannot be unlocked early and cannot be moved into a waiter. That is why the condition-variable example uses `unique_lock`.
- Copying the guarded data out from under a lock and then using the copy is fine. Returning a reference to the guarded data after unlocking is not.
- `std::mutex` is not recursive. Locking it twice on the same thread deadlocks. `std::recursive_mutex` exists and usually means the design is tangled.
- Exceptions: if a thread function throws and does not catch, `std::terminate` is called. Catch at the thread boundary or do not throw (T24).

## In this folder

- `examples/mutex_workers.cpp` increments a counter from two threads under `lock_guard` and joins both. The result is 2000.
- `examples/condition_queue.cpp` waits on a predicate and publishes `ready` under the mutex before `notify_one`.
- Exercises: [exercises/README.md](exercises/README.md).

`std::jthread` (C++20) joins in its destructor. This course uses `std::thread` and an explicit join so the lifetime is visible.

Interview checkpoint: [interview.md](interview.md).
