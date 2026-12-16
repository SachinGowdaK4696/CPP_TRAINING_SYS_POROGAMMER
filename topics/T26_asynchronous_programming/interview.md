# T26 Interview

## Q1. What does the consumer observe if a promise is destroyed without `set_value` or `set_exception`?

**Strong answer.** `future::get` throws `std::future_error` with the code `broken_promise`. The shared state is ready with an error, not left waiting forever. I still treat that as a bug in the producer: every path, including an early return, should set a value or an exception on purpose. `packaged_task` does that when the callable throws. A bare promise does not.

**Weak signal.** "The future waits forever, so I add a timeout somewhere."

**Follow-up.** How many times may you call `get_future` and `get`?

## Q2. Why specify `std::launch::async`?

**Strong answer.** The default launch policy is implementation-defined. It may defer the callable until `get` on the same thread. Deferred work deadlocks if `get` is called on a thread that was supposed to produce data the task needs, and it surprises anyone who thought a thread had started. `std::launch::async` requires a new thread. I also remember that the destructor of a future returned by `async` can block until that thread finishes.

**Weak signal.** "async always starts a thread. The policy is documentation."

**Follow-up.** What is `std::launch::deferred` useful for?

## Q3. Why is a `packaged_task` stored in a `shared_ptr` inside the pool's queue?

**Strong answer.** `packaged_task` is move-only. `std::function` requires a copyable target. A `shared_ptr` to the task gives the queued lambda something it can copy, and the last copy destroys the task after it has run. The future the caller holds shares the state, not the task object. I do not copy the task by writing a fake copy constructor. If I can use a move-only queue type, I do not need the shared pointer. C++17 `std::function` cannot hold the task directly.

**Weak signal.** "shared_ptr makes the task thread-safe."

**Follow-up.** Where does an exception thrown by the callable go?

## Q4. Two threads call `std::call_once` with the same flag and a function that increments a counter. How many increments happen, and what if the function throws?

**Strong answer.** One increment if the function returns. The other thread waits until the first call finishes. If the function throws, the once_flag is not set and a later `call_once` may run the function again. I use it for initialization that must happen once, not for a counter I expect to keep increasing. The callable should not assume it can run twice successfully, but it must be safe if a throw causes a retry.

**Weak signal.** "call_once is a mutex I lock around the increment every time."

**Follow-up.** Why is a function-local static not always a replacement?

## Q5. You are reviewing `thread_local std::vector<std::byte> scratch` used on a pool thread to avoid allocating per job. What do you check?

**Strong answer.** I check that the scratch is cleared at the start of each job, because the next job on that worker sees the same vector. I check the bound: a `reserve` once, and a refusal to grow without limit, or the pool thread quietly becomes an allocator. I check destruction: when the worker is joined, the thread_local destructor runs, and it must not touch pool objects that are already destroyed. Thread-local is the right place for true per-thread scratch. It is the wrong place for data a different thread must read; that needs an explicit handoff.

**Weak signal.** "thread_local means each job gets a fresh vector."

**Follow-up.** What does the pool destructor do with workers that are blocked in `wait`?

## Q6. A request path does `std::async` per frame and never stores the future, relying on the temporary's destructor. What is the operational problem?

**Strong answer.** The temporary future from `async` blocks in its destructor until the task finishes. The call site is synchronous and also pays for a thread start, or it deadlocks if the task needs the calling thread. There is no queue bound. I want a pool with a fixed number of workers and a bounded queue that rejects or counts drops when it is full. The caller either waits on a future it stored on purpose or does not pretend the work is asynchronous. Fire-and-forget is `detach` with a worse name if you discard the future and the implementation does not block... For `std::async`, discarding the future blocks. That is the bug I would write on the review.

**Weak signal.** "The temporary future makes it asynchronous and non-blocking."

**Follow-up.** How do you cancel work that is already queued? Be honest about what `std::future` cannot do.
