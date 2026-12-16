# T26 Exercises

## 1. Trace

A `std::promise<int>` is moved into a worker that always calls `set_value(21)`. The main thread calls `future.get()` and then `join`. What does `get` return, and why is a second `get` on that same future not part of a correct program?

## 2. Fix the code

Build a pool of two workers. `submit` queues a `packaged_task` and returns its future. The destructor stops the workers, notifies them, and joins. Submit two jobs that return 20 and 22. The sum of the two `get` calls is 42. Do not start a thread per job.

```cpp
std::future<int> left = std::async(std::launch::async, [] { return 20; });
std::future<int> right = std::async(std::launch::async, [] { return 22; });
```

The draft works and creates unbounded threads. A compiling solution is `../solutions/packaged_pool.cpp`.

## 3. System question

A driver initializes a memory-mapped device with `std::call_once` from several worker threads. The initializer can fail because the device node is missing. Should a throw leave the flag unset, and how do you stop the workers from retrying forever on a permanent failure?
