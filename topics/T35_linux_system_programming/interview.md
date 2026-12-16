# T35 Interview

## Q1. What is a file descriptor, and who closes it?

**Strong answer.** It is an integer the kernel uses to find an open file, socket, pipe, or epoll instance in this process. The process closes it, or the kernel closes the table at `exit`. In C++ I wrap it so the destructor closes it on every return, including an error return. I check `close` in the rare case where I must report a flush error on a file, and I still do not leak the descriptor if `close` fails. A long-running loop that opens and forgets to close dies at the nofile limit.

**Weak signal.** "The garbage collector closes descriptors." C++ does not have one.

**Follow-up.** What does `read` returning zero mean on a pipe?

## Q2. What does epoll tell you, and what does it not guarantee about the following `read`?

**Strong answer.** It tells you the descriptor was ready for the requested events, or that the timeout fired. Level-triggered `EPOLLIN` means a readable state was observed. It does not reserve the bytes for you. Another thread can read them first, and a socket can still return `EAGAIN` if you use non-blocking mode and lose the race. I still set a timeout so a stuck peer fails the wait instead of parking the thread forever. Edge-triggered mode requires draining until `EAGAIN` and is easier to get wrong. I start with level-triggered.

**Weak signal.** "epoll_wait returns the bytes."

**Follow-up.** Why is a busy `read` loop worse than epoll for a thread that also has a deadline?

## Q3. Why is `printf` in a signal handler a defect even when it "works" on your machine?

**Strong answer.** The handler can run in the middle of another `printf`, or in the middle of `malloc`. Those functions are not async-signal-safe. The behavior is undefined even if the program has not crashed yet. I set a `volatile sig_atomic_t` or I write to a self-pipe / signalfd from a context that is allowed to do it, and I do the real logging in ordinary code. The example blocks `SIGUSR1` and reads it from a signalfd so the handler does not exist at all.

**Weak signal.** "printf is safe if I only call it from one handler."

**Follow-up.** What does `sigprocmask` change before `signalfd` is created?

## Q4. A parent forks and the child writes one byte to a pipe. What must each side close, and what must the parent call besides `read`?

**Strong answer.** The child closes the read end. The parent closes the write end. Otherwise a later EOF never arrives, because a write end is still open in the process that is waiting to read it. The parent `waitpid`s so the child does not stay a zombie. The child `_exit`s. It does not return through C++ destructors that assume they are the only process, and it does not `fork` from a multithreaded parent unless it is about to `exec`. The solution in this topic is that sequence.

**Weak signal.** "fork copies the threads and the parent can ignore the child."

**Follow-up.** What is duplicated by `fork` that surprises people who only think about memory?

## Q5. You are reviewing `mmap` of a device file that the decoder writes while the kernel driver also writes it. What do you require?

**Strong answer.** I require a documented ownership rule for the bytes: a length the driver publishes, a generation counter, or an interrupt that means "this region is stable". A mapping is not a mutex. I also require `munmap` on the shutdown path and a check for `MAP_FAILED`. If the region is cache-incoherent, the driver documentation has to say how the CPU sees the DMA bytes (T33). I do not treat the mapped pointer as a `vector` and resize it.

**Weak signal.** "mmap is zero-copy, so it is synchronized."

**Follow-up.** Why must you not `delete` a mapped pointer?

## Q6. How do systemd and `PREEMPT_RT` show up in a design review if this folder does not boot either of them?

**Strong answer.** systemd is the process supervisor: the unit decides the user, the restart policy, and what "ready" means. A service that forks itself into the background fights the unit. I stay in the foreground and let the manager restart on failure. `PREEMPT_RT` reduces kernel latency so a high-priority thread is not stuck behind a long kernel critical section. It does not bound my own `malloc` or my own unbounded loop. I still design the thread priorities and the memory bound (T34). I mention both as the deployment context and I do not claim the laptop running this example is an RT system.

**Weak signal.** "PREEMPT_RT makes the C++ real-time."

**Follow-up.** What belongs in the service unit rather than in `main`?
