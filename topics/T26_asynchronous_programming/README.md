# T26 Asynchronous programming

## Outcome

You can connect a `promise` to a `future`, launch work with `std::async` and with `std::packaged_task`, and shut down a small thread pool by joining its workers. You can run a one-time initialization with `std::call_once`, and you can keep per-thread state in `thread_local` without pretending it is a process-wide variable.

## Why it matters on a system

A service that blocks a real-time thread on a slow file, or that starts a thread per request and never joins it, fails in production the same way: work has no owner and no completion signal. Futures make completion visible. They do not remove the need for a bound on how much work is queued. `call_once` and `thread_local` are the two tools people reach for when a global almost works. A lead asks who calls `get`, who is joined, and what happens when the promise is destroyed without a value.

## The rule

A **`std::promise<T>`** holds the writing end of a shared state. **`std::future<T>`** holds the reading end. `get_future` may be called once. `set_value` or `set_exception` may be called once. `future::get` waits and returns the value, or rethrows the stored exception. A second `get` is undefined for a normal future (`shared_future` can be read more than once). If the promise is destroyed without setting a value, `get` throws `std::future_error` with `broken_promise`.

**`std::async`** runs a callable and returns a future. `std::launch::async` starts a new thread. `std::launch::deferred` runs the callable on the thread that calls `get`. The default policy is implementation-defined and may be either. Say `std::launch::async` when you need a thread. The future's destructor for a future from `async` may block until the task finishes. That surprise is why a stored async future is a join in disguise.

**`std::packaged_task`** wraps a callable, produces a future, and stores the result when the task is invoked. It is the piece a pool uses: the pool stores the task, the caller waits on the future. `packaged_task` is move-only. To put it in a copyable `std::function`, the example shares it with `shared_ptr`.

A **thread pool** owns N workers, a mutex, a condition variable, and a queue. `submit` enqueues and notifies. The destructor sets a stop flag, notifies all, and joins. Workers exit when the flag is set and the queue is empty, so work already accepted is not dropped. Do not destroy the pool while another thread is still inside `submit`.

**`std::call_once`** with a `std::once_flag` runs a callable once even if several threads race the call. If the callable throws, the flag is not set and a later call may try again.

**`thread_local`** objects exist once per thread. They are destroyed when the thread ends. They are not shared, and they are not a substitute for a mutex. A `thread_local` that points at a shared structure still needs a synchronization story for that structure.

```cpp
std::call_once(flag, init);
```

## Pitfalls

- `future::get` from two threads on the same future is a race. Share a `shared_future` if several waiters need the value.
- Forgetting `set_value` on every path, including exceptions, breaks the consumer. `packaged_task` stores the exception for you. A bare promise does not.
- `std::async` without `launch::async` may not start work until `get`. Deadlock follows if the same thread was supposed to produce a value the deferred task needs.
- A pool that catches nothing: if the queued `std::function` throws, the worker thread terminates the process. `packaged_task` captures the exception inside the task so it does not escape the worker.
- `thread_local` with a non-trivial destructor on a thread created by a library you do not join is a shutdown-order bug.

## In this folder

- `examples/promise_and_async.cpp` moves a promise into a thread and also launches `std::async` with `std::launch::async`.
- `examples/once_and_local.cpp` shows `call_once` running once and a `thread_local` value that differs per thread.
- Exercises: [exercises/README.md](exercises/README.md). The solution is a two-worker pool.

Interview checkpoint: [interview.md](interview.md).
