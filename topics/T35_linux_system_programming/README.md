# T35 Linux system programming

## Outcome

You can name a file descriptor and close it on every path. You can move bytes through a pipe, wait for readability with epoll, map anonymous memory, and arm a `timerfd`. You can say which functions are async-signal-safe and why `printf` in a signal handler is a defect. You can `fork`, talk to the child through a pipe, and `waitpid`. These programs are Linux-only and they exit on their own. They do not daemonize.

## Why it matters on a system

Services and device gateways on Linux are processes, descriptors, and readiness. The bugs are a leaked descriptor in a long-running loop, a blocking `read` on a thread that was supposed to stay responsive, and a signal handler that calls into the heap. A lead wants the ownership of each descriptor and the shutdown path: who closes, who reaps, who unmaps.

## The rule

A **file descriptor** is an integer index into the process's table. `read`, `write`, `close`, `dup`, and the socket calls use it. `close` releases it. A leaked descriptor hits `RLIMIT_NOFILE` and the process starts failing opens. RAII that closes in the destructor is the default in C++. Check the return of `read` and `write`. A short write is not a hard error on every fd type, but a pipe write of two bytes that returns less than two is a failure you handle, not a value you ignore.

A **pipe** is a kernel byte buffer. The write end and the read end are two descriptors. Closing the write end makes `read` return zero. This is the small IPC tool. Sockets, SysV and POSIX message queues, and shared memory are the larger ones. Pick the one whose lifetime and bound you can explain.

**epoll** waits until a set of descriptors is ready or a timeout fires. `epoll_create1`, `epoll_ctl` with `EPOLLIN`, then `epoll_wait`. It is readiness, not "data is still there when you read": another thread can drain the fd. The example uses a pipe so the write happens in the same process before the wait, with a one-second timeout so a bug fails the process instead of hanging. Edge-triggered epoll (`EPOLLET`) requires you to read until `EAGAIN`. Level-triggered is the easier default.

**mmap** maps a file or anonymous pages into the address space. `MAP_ANONYMOUS` is memory, not a filesystem. `munmap` releases it. The pointer is not a `new` pointer and must not be `delete`d. Shared mappings are a way to share bytes with another process; they still need a synchronization protocol.

**timerfd** turns a timer into a descriptor. A `read` returns a `uint64_t` count of expirations. It fits the same epoll loop as sockets. Signals can be turned into a descriptor with **signalfd** after the signal is blocked with `sigprocmask`. The example blocks `SIGUSR1`, creates the signalfd, sends the signal to itself, and reads a `signalfd_siginfo`. That is easier to get right than a handler.

**Signal safety.** A handler that runs asynchronously may interrupt almost any function. Only async-signal-safe functions (the POSIX list: `write` on a known fd, `_exit`, `sig_atomic_t` stores, and so on) may be called. `printf`, `malloc`, and most of the C++ standard library are not safe there. A handler that sets a `volatile sig_atomic_t` or that writes one byte to a self-pipe is the classic pattern. Prefer signalfd or a dedicated thread blocked in `sigwait` so the rest of the program stays ordinary C++.

**Processes.** `fork` duplicates the caller. The child should `_exit` rather than return from `main` or unwind C++ objects that were not written for a forked child. The parent `waitpid`s or it creates a zombie. File descriptors are duplicated. Close the end you do not use in each process or the pipe will not see EOF.

Copy-on-write, `execve`, `dup`, `O_CLOEXEC`, virtual memory, partial I/O, local IPC, and TCP are T43 through T47. This topic is the descriptor, the signal, and the one pipe.

**systemd and PREEMPT_RT** are the deployment and latency context. A unit file decides restart policy, user, and dependencies. `PREEMPT_RT` makes more of the kernel preemptible so a high-priority thread waits less on kernel locks. It does not make a `malloc` in your loop real-time. Those are lecture topics; this folder does not install a service or boot an RT kernel.

## Pitfalls

- Ignoring `EINTR` on a blocking `read` when a signal is handled by a handler. signalfd avoids that class of bug for the signal you blocked.
- `epoll` on a descriptor you then close and reuse. The registration must be updated. `EPOLL_CLOEXEC` keeps the epoll fd out of children.
- `fork` after threads exist. Only the forking thread is duplicated. Mutexes held by other threads stay locked in the child. Do not fork a multithreaded process except to `exec`.
- Mapping a file and assuming the bytes stay stable while another process writes it.
- A handler that calls `std::cout`.

## In this folder

Built only when `CMAKE_SYSTEM_NAME` is Linux.

- `examples/pipe_epoll.cpp` writes two bytes to a pipe and waits for `EPOLLIN`.
- `examples/mmap_timer_signal.cpp` maps an anonymous page, waits for a one-millisecond timerfd, and reads `SIGUSR1` from a signalfd.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
