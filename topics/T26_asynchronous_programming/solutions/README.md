# T26 Solutions

## 1. Trace

`get` returns 21 and the shared state is consumed. A second `get` on that `std::future` is undefined. `shared_future` is the type that allows more than one read. `join` still runs so the worker is not joinable at destruction. `examples/promise_and_async.cpp` is this sequence plus an `std::async` launch.

## 2. Fix the code

See [packaged_pool.cpp](packaged_pool.cpp). Two workers wait on a condition variable. `submit` wraps the callable in a `packaged_task` held by `shared_ptr`, queues a copyable lambda, and returns the future. The destructor sets `stop_`, calls `notify_all`, and joins. Jobs already in the queue run before a worker sees an empty queue and the stop flag. `main` gets 20 and 22 before the pool is destroyed.

## 3. System question

A throw from the `call_once` callable does not set the flag, so another thread will try again. That is the right behavior for a transient failure only if someone backs off. A missing device node is permanent. I would store the failure in an `error_code` or a `std::optional<std::error_code>` that the initializer sets without throwing, and leave the once_flag set so later callers observe the same failure instead of hammering `open`. Retry belongs in a supervisor with a delay and a limit, not in every worker's next call. Throwing out of `call_once` also forces every waiter to handle the exception. An error code matches an exception-free driver.
