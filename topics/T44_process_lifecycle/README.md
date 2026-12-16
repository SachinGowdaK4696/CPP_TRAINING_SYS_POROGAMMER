# T44 Process lifecycle

## Outcome

You can explain what `fork` copies, what copy-on-write delays, and what `execve` replaces. You can reap a child with `waitpid`, name a zombie and an orphan, and say which signals cannot be caught. You can duplicate a descriptor with `dup` / `dup2` and set `O_CLOEXEC` at creation so an `exec` does not leak it.

## Why it matters on a system

A parent that never `waitpid`s fills the process table with zombies. A child that `exit`s instead of `_exit` flushes `stdio` buffers the parent still owns. A descriptor created without close-on-exec survives into a program the child just `exec`'d, which is how a privileged socket ends up in a helper. A lead wants the PID, the address space, and the descriptor table described as three different objects.

## The rule

`fork` creates a new process. The child has its own PID and its own address space. Linux implements the logical copy with **copy-on-write**: the pages are shared read-only until one side writes, and that write faults in a private copy. That is an implementation of `fork`, not a C++ object model. Only the calling thread is duplicated. Mutexes held by threads that were not copied stay locked in the child. After `fork` in a multithreaded process, the child may safely call only async-signal-safe functions until `execve`.

`execve` replaces the process image and keeps the PID. Descriptors marked close-on-exec are closed. The others remain, with the same open file description. `waitpid` collects the termination status. Without it the child stays a **zombie**: a process-table entry, not a running CPU consumer, and not the address space it used to have. An **orphan** is a child whose parent has already exited. It is reparented to init or to a subreaper, which can reap it.

`ps` states you should be able to say out loud: running or runnable, interruptible sleep (a signal can wake it), uninterruptible sleep (typically I/O inside the kernel), stopped, and zombie. **SIGKILL** and **SIGSTOP** cannot be caught, blocked, or ignored. **SIGSEGV** can be caught. A handler is not a way to repair an arbitrary bad pointer. Prefer `sigaction` to the old `signal` interface. The handler itself is still limited to async-signal-safe calls (T35). A flag of type `volatile sig_atomic_t`, or a byte on a self-pipe, is the usual handoff.

A **file descriptor** is an index. The **open file description** behind it holds the offset and the status flags such as `O_NONBLOCK`. `fork` duplicates the index. Parent and child indexes refer to the same description, so they share the offset. `dup` and `dup2` add another index to that same description. `dup2` closes the target index first if it was open. The close-on-exec flag is per index, not per description. Set it at creation with `O_CLOEXEC`, and duplicate with `F_DUPFD_CLOEXEC`, so there is no window where the new index is visible to an `exec` without the flag. A later `fcntl(F_SETFD, FD_CLOEXEC)` races with another thread that `exec`s.

The child uses `_exit` when `exec` fails. `exit` runs `atexit` handlers and flushes `stdio` buffers inherited from the parent.

## Pitfalls

- Calling `malloc`, `printf`, or a C++ destructor in the child between `fork` and `exec`.
- Ignoring `EINTR` from `waitpid`. A caught signal makes the call return -1 and the child is still unreaped.
- Assuming `SIGKILL` can be handled "just to log". It cannot.
- Using `dup` and then setting `FD_CLOEXEC` as two steps in a multithreaded process.

## In this folder

Built only on Linux.

- `examples/fork_exec.cpp` runs `/bin/true` through `fork` and `execlp`, and the parent reaps it.
- `examples/cloexec_dup.cpp` opens `/dev/null` with `O_CLOEXEC` and duplicates it with `F_DUPFD_CLOEXEC`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
