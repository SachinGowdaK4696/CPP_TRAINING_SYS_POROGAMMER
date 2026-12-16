# T35 Solutions

## 1. Trace

A return of 1 means one descriptor in the set became ready before the timeout. The example then checks that the ready fd is the read end and reads `hi`. A return of 0 means the timeout fired and nothing was ready. That is a failure in `examples/pipe_epoll.cpp` because the write happened before the wait. A return of -1 is an error (`EINTR` if a handler interrupted the wait).

## 2. Fix the code

See [fork_pipe.cpp](fork_pipe.cpp). The parent creates the pipe and forks. The child closes the read end, writes `z`, closes the write end, and `_exit`s with 0 only if the write succeeded. The parent closes the write end, reads one byte, and `waitpid`s. The status must be a normal exit of 0. Returning from the child would run destructors and can run `atexit` handlers that were not written for a second process.

## 3. System question

`std::cerr` and `malloc` are not async-signal-safe. Calling them from a handler that interrupted arbitrary code is undefined, even if a given run prints the line. The retry queue is also a data race if the handler mutates a `std::vector` the thread uses.

Block the signal and wait with `signalfd` or `sigwait` on a thread that is allowed to log, or have the handler only set a `volatile sig_atomic_t` / write a byte to a self-pipe. Put the socket on epoll with a timeout so the service thread wakes without a signal. Log and schedule the retry in that thread, where the C++ library is legal. The handler stays empty or disappears.
