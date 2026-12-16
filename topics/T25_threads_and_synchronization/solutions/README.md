# T25 Solutions

## 1. Trace

Each thread holds one mutex and waits for the other. That wait never ends. It is a deadlock, not a data race. `std::scoped_lock` on both mutexes at every site locks them with the same deadlock-avoidance algorithm, so the call sites do not invent opposite orders. One mutex for both balances is the simpler design when the two fields always change together.

## 2. Fix the code

See [scoped_transfer.cpp](scoped_transfer.cpp). `transfer` takes `std::scoped_lock lock(from_, to_)` and then updates both balances. The getters take a `lock_guard` on the one mutex that guards the field they return, and they return by value so the caller does not hold a reference into the guarded data. The single-threaded `main` checks 6 and 4. It does not prove the absence of a deadlock under concurrency; the lock type is what removes the order bug.

## 3. System question

After `main` returns, the vector is destroyed while the detached thread may still push or read it. That is a data race and a use-after-lifetime, which is undefined. Detach also means shutdown cannot wait for the last line to land.

Own the logger thread with an object that sets a stop flag under the mutex, notifies the condition variable, and `join`s in its destructor before the vector dies. The thread function catches exceptions so they do not escape the thread. The vector is either guarded by that mutex or owned exclusively by the logger thread and only fed through a queue.
