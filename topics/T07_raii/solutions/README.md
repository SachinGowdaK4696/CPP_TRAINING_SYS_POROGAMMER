# T07 Solutions

## 1. Trace

Move steals the id and sets the source to the empty sentinel. `dest`'s destructor releases id `4`. `source`'s destructor sees the sentinel and does not release it again. That is why the empty state must be safe to destroy.

## 2. Fix the code

See [scoped_lock_count.cpp](scoped_lock_count.cpp). Both functions hold a `std::lock_guard<std::mutex>` for the whole access. The guard's destructor unlocks on every return path. `mutex_` is `mutable` because locking changes the mutex, not the logical value, and `get` is `const`. `value_` is only touched while the mutex is held.

This single-threaded `main` does not prove the locking is correct under concurrency. It does make the critical section exception-safe and impossible to forget on a future early return.

## 3. System question

At the read, nobody owns the characters. `name` was destroyed when the function returned, and `string_view` did not allocate a copy. The registry holds a dangling view. That is undefined behavior when it is used.

If the registry must keep the name, it stores an owning `std::string` (or another owner) and copies or moves into that storage before the caller returns. Callers that only need the name for the duration of a call can still pass `string_view`, and the registry must not save it.
