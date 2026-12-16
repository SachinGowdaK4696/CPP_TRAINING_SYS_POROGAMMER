# T25 Interview

## Q1. What happens if a `std::thread` is destroyed while it is still joinable?

**Strong answer.** `std::terminate`. The destructor does not join and does not detach. I join on every path, including the exception path, which is why the join belongs in a destructor of an owner that outlives the work. Detach is a different contract: the thread must not touch objects that can die, and I no longer have a handle to wait on at shutdown. I do not detach to silence the terminate.

**Weak signal.** "The destructor joins automatically." That is `std::jthread` in C++20, and only if you actually use it.

**Follow-up.** What does the thread function do if it throws?

## Q2. Which lock type do you pass to `condition_variable::wait`, and why?

**Strong answer.** `std::unique_lock<std::mutex>`. `wait` must unlock the mutex while the thread is blocked and lock it again before returning. `lock_guard` cannot unlock early and is not movable. The wait also takes a predicate, or I loop on the predicate myself, so a spurious wakeup and a notify that happened before `wait` both recheck the real condition under the lock.

**Weak signal.** "Any lock works. notify wakes exactly one waiter that is already inside wait."

**Follow-up.** Why do you set the predicate under the mutex before notify?

## Q3. Two threads each lock mutex A then B, except one of them locks B then A. What fails, and what do you write instead?

**Strong answer.** A deadlock. Each holds one mutex and waits for the other. `std::scoped_lock` locks both with a defined algorithm so the order does not depend on the call site, as long as every site uses `scoped_lock` on the same pair and not a manual order. I also ask whether one mutex could guard both pieces of data. Two mutexes are a design, not a default.

**Weak signal.** "The operating system detects the deadlock and throws."

**Follow-up.** Why is a recursive mutex the wrong fix?

## Q4. A shared configuration is read on every request and written on SIGHUP. Someone reaches for `shared_mutex`. What do you require?

**Strong answer.** Every read takes `shared_lock` and every write takes `unique_lock` on that same `shared_mutex`. A plain read beside a locked write is still a data race. I require that the write does not happen so often that readers pile up behind a long exclusive section, and that the critical section does not call back into code that locks the same mutex. If the config is replaced by publishing a `shared_ptr` to an immutable snapshot, readers do not need a shared mutex at all. I pick that when the read path should not take a lock.

**Weak signal.** "shared_mutex makes reads lock-free."

**Follow-up.** What does `shared_lock` allow that `unique_lock` does not?

## Q5. You are reviewing a worker that copies a `std::string` under the lock, unlocks, then logs the copy. Is the copy enough?

**Strong answer.** Yes for the string's data: the copy owns its characters, and the logger does not need the mutex. The copy itself must happen while the lock is held if another thread can mutate the source. I still look at what else was read under that lock and used after the unlock. A pointer copied out from under the lock is not a snapshot. I also do not hold the lock while logging if the logger can take the same lock or block for long.

**Weak signal.** "Once I copied the pointer to the string, I can unlock."

**Follow-up.** Where would you join this worker during shutdown?

## Q6. A condition variable wakes a pool of workers, and the notifier uses `notify_one` after pushing one job. A reviewer changes it to `notify_all` "to be safe". What do you say?

**Strong answer.** `notify_one` matches one job: one worker should wake. `notify_all` wakes every worker, and all but one recheck the predicate and sleep again. That is a thundering herd, correct but wasteful, and it is the right call when the predicate might be true for several waiters (broadcast shutdown, for example). I want shutdown to set a `stop` flag under the mutex and `notify_all`, and I want a normal push to `notify_one`. Using only `notify_all` is not more correct if the predicate is right. Using `notify_one` for shutdown can leave waiters asleep if the flag logic is wrong. The predicate and the notify kind have to match.

**Weak signal.** "notify_all is the correct notify. notify_one drops wakeups."

**Follow-up.** What flag do you set so a waiter can leave on shutdown even when the queue is empty?
