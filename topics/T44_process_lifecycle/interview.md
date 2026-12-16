# T44 Interview

## Q1. What does `fork` copy, and what does copy-on-write change?

**Strong answer.** The child gets a new PID and a new address space that behaves as a copy of the parent's at the moment of the call. Linux shares the physical pages until one side writes. That write takes a minor fault and the writer receives a private copy. Threads other than the caller are not in the child. Descriptor indexes are duplicated and still refer to the same open file descriptions, so the file offset is shared. I do not describe copy-on-write as a C++ copy constructor. It is the kernel's implementation of `fork`.

**Weak signal.** "`fork` copies every byte immediately and copies every thread."

**Follow-up.** What is still shared after the child writes one byte of a previously shared page?

## Q2. How do `fork`, `execve`, and `waitpid` differ?

**Strong answer.** `fork` creates a process. `execve` keeps the PID and replaces the program image. `wait` and `waitpid` do not create or replace anything. They collect a child's exit status so the process-table slot can be freed. `waitpid` can name the child and can be told not to block. I check the status with `WIFEXITED` and `WEXITSTATUS`, and I retry when `errno` is `EINTR`.

**Weak signal.** "`exec` starts a new PID, and `wait` kills the child."

**Follow-up.** Why does the child call `_exit` if `execlp` returns?

## Q3. A zombie is visible in `ps`. Is it using CPU or the memory of the dead program?

**Strong answer.** It has exited. The parent has not collected the status, so the kernel keeps a process-table entry with that status. It is not scheduled, and it does not hold the address space it had while running. The cost is the table slot. Enough zombies and the machine cannot create processes. The fix is `waitpid` in the parent, or a subreaper that reaps orphans if the parent has gone away.

**Weak signal.** "A zombie is a thread stuck in a loop, so it burns a core."

**Follow-up.** What is an orphan, and who reaps it?

## Q4. Which descriptors does the program after `execve` still have?

**Strong answer.** Descriptors that do not have close-on-exec stay open and keep their offsets and status flags. Descriptors created with `O_CLOEXEC`, or marked `FD_CLOEXEC`, are closed by a successful `exec`. I set the flag in the `open` or `socket` call. A separate `fcntl` after `open` loses if another thread `exec`s in between. `dup2` onto a live target closes that target first. The new index does not inherit close-on-exec from the source unless I used `F_DUPFD_CLOEXEC` or set the flag myself.

**Weak signal.** "`exec` closes every descriptor except 0, 1, and 2."

**Follow-up.** Do the parent and the child share the file offset after `fork` and before `exec`?

## Q5. You are reviewing a supervisor that forks a worker and wants a log line if the worker is killed. The author catches SIGKILL. What do you say?

**Strong answer.** SIGKILL and SIGSTOP cannot be caught, blocked, or ignored. The supervisor learns about the death from `waitpid`, and the status says it was signaled. A catchable signal such as SIGTERM is how I request a graceful stop. The handler, if I install one with `sigaction`, only sets a `sig_atomic_t` or writes a self-pipe. Logging happens in normal code. I do not install a SIGSEGV handler to keep running after a bad pointer.

**Weak signal.** "Install a handler for every signal, including SIGKILL, and log inside it."

**Follow-up.** What process state is a thread in while it blocks in a disk read that the kernel will not interrupt?

## Q6. The process is multithreaded and a request handler calls `fork` to run a shell helper. What has to be true before you accept that?

**Strong answer.** The child must `exec` immediately, and the only calls before `exec` must be async-signal-safe. Otherwise it runs with one thread and with mutexes that other threads held at the `fork`. Those mutexes never unlock. I also set `O_CLOEXEC` on every descriptor the helper must not inherit. If the helper needs a specific stdin, I `dup2` it after `fork` and before `exec`. I would rather spawn through a single-threaded supervisor, or `posix_spawn`, than `fork` from the request pool. The failure mode is a child that deadlocks on a lock it cannot see.

**Weak signal.** "`fork` copies the mutexes as unlocked because the child is a new process."

**Follow-up.** Why is `exit` in that child worse than `_exit` when the `exec` fails?
