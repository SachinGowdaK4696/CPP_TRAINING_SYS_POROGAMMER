# T48 Interview

## Q1. What does `strace` answer that `perf` does not, and the reverse?

**Strong answer.** `strace` shows system calls, their arguments, return values, `errno`, and how long each call blocked. I use it when a thread is stuck in the kernel or when `open` and `connect` are failing. `perf` samples CPU time and can record call graphs. I use it when a core is busy in user code. `strace` will not show a pure user-space spin, and `perf top` will not show that `read` returned `ECONNRESET`. I attach `strace` only when pausing the process is acceptable.

**Weak signal.** "`strace` is a slower debugger. It prints the bug."

**Follow-up.** Why can `strace -p` change the timing of the bug you are chasing?

## Q2. What has to be true before a core dump is worth opening?

**Strong answer.** The core is from this binary. I have the executable, the shared libraries it loaded, and debug symbols or a build id that fetches them. `ulimit -c` or the systemd core pattern actually allowed the dump. In gdb I start with `thread apply all bt full`, not with the first frame of the crashing thread alone. I treat the backtrace as the delivery of the fault. If the bug is heap corruption, the crashing frame may be an innocent allocator.

**Weak signal.** "Open the core in gdb on my laptop. The source is the same."

**Follow-up.** What does a missing symbol file do to the `bt` you are about to paste into the incident channel?

## Q3. One thread is at 100% CPU. Walk the first five minutes.

**Strong answer.** `top -H -p PID` identifies the thread. I sample it with `perf top` or a short `perf record -g`, and I take one gdb backtrace to see if it sits in a lock, a CAS loop, a parser, or a logging formatter. I compare the stack to a known-good capture. I do not optimize the function perf names until I know it is on the hot path of the release build. The fix is measured again with the same workload.

**Weak signal.** "The process is busy, so I add another thread to help."

**Follow-up.** How do you tell a useful spinlock from a livelock that will never finish?

## Q4. The process is up and stops making progress. What do you capture before anyone restarts it?

**Strong answer.** Two passes of `thread apply all bt`, a few seconds apart, plus `strace` on the stuck TID if I am allowed to stop it, plus `ss` if the work is network. I look for every worker waiting on the same lock, a condition variable whose predicate cannot become true, a pool with no idle thread, and a `read` on a peer that will not send. I write down queue depths if the process exposes them. Then a restart can be the mitigation. The stacks are the evidence the restart would have destroyed.

**Weak signal.** "Restart it. If it comes back, it was a transient network blip."

**Follow-up.** What would identical backtraces on the second capture tell you that a single capture cannot?

## Q5. How do you run the memory-growth investigation so a restart is not the only outcome?

**Strong answer.** I put RSS, PSS, allocator in-use, queue depth, and session count on one graph. `smaps_rollup` separates anonymous memory from file cache. A heap profile names the allocation site. I look for cycles, caches with no cap, and `clear` that keeps `capacity`. ASan's leak detector belongs on a replay, not on the production latency path. The patch has a soak and a number: RSS must stay under a line for N hours at the target rate. T43 is the counter definitions I use in that sentence.

**Weak signal.** "RSS went up, so there is a leak in `malloc`. Replace the allocator."

**Follow-up.** Why can RSS rise for an hour and still be a correct arena cache?

## Q6. The crash is release-only, and a second bug is `EMFILE` after a day. How do you keep those investigations apart?

**Strong answer.** The release-only crash is a candidate for undefined behavior under optimization: lifetime, race, aliasing, alignment. I reproduce at the release optimization level with symbols, then with sanitizers. `EMFILE` is a descriptor leak. I count `/proc/PID/fd` over time and `lsof` to see which kind of object grows. I do not mix the fixes. A sanitizer build that also changes the close path can hide one bug while chasing the other. Each one gets its own test: a crash input, and an open/close loop that must return to the baseline fd count.

**Weak signal.** "Ship the debug build. It does not crash, and the fd limit is an ops setting we can raise."

**Follow-up.** Why is raising `RLIMIT_NOFILE` a mitigation with an expiration time?
