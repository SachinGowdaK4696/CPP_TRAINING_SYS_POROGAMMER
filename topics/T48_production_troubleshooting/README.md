# T48 Production troubleshooting

## Outcome

You can pick `gdb`, `strace`, `perf`, ASan, or `ss` from the question you are asking. You can walk a core dump without claiming the backtrace is the root cause. You can run the four investigations this course treats as standard: a core at 100%, a memory climb, a hang, and a crash that exists only in the release build.

## Why it matters on a system

A lead who answers "I would add logs and redeploy" has not preserved the evidence. The core, the maps, the fd table, and the thread stacks exist now and will not exist after a restart. The restart can be the mitigation. It is not the investigation.

## The rule

| Tool | The question it answers |
| --- | --- |
| `gdb` and a core | Where were the threads, and what were the locals, if symbols match |
| `strace -ff -tt -T -p PID` | Which system call is blocked or failing, and with which `errno` |
| `ltrace -p PID` | Which dynamic library calls are happening |
| `perf top`, `perf record -g` | Where CPU time is spent, including the call stack |
| ASan / UBSan | Invalid addresses, use-after-free, and many cases of undefined behavior on the inputs you ran |
| ThreadSanitizer | Data races. A separate build from ASan |
| Valgrind Memcheck | Memory errors in a test process that can tolerate the slowdown |
| `lsof -p PID`, `ls /proc/PID/fd` | Which descriptors are open |
| `ss -tanp`, `ss -lntp` | Socket state, including CLOSE_WAIT and the listen backlog |
| `tcpdump` | What is on the wire |

These tools are commands. The example does not shell out to them. It counts `/proc/self/fd` so the fd-leak check is something you can run.

**Core dump.** `ulimit -c unlimited`, reproduce, `gdb ./app core`, then `bt`, `info threads`, `thread apply all bt full`. You need the same binary, the same shared libraries, and symbols or a build id that finds them. A backtrace is the state at the dump. The earlier corruption may be in another frame or another thread.

**CPU at 100%.** `top`, then `top -H -p PID` for the thread. Map that TID to a gdb thread. `perf top` or `perf record -g` for the stack. Look for a spin, a CAS retry, a parse hot spot, and a log on the hot path. Compare with a baseline. Fix, then measure again (T30).

**Memory climb.** Graph RSS, PSS, heap, queues, sessions, and request rate. Separate arena cache from leaked objects (T43). ASan leak detection or a heap profile for the allocation site. Look at `shared_ptr` cycles and containers that only `clear`. Soak-test the fix against a growth limit.

**Hang.** Capture every thread's backtrace twice. If the stacks do not move, look for a lock cycle, a condition variable whose predicate is never set, a blocking `read`, or a pool whose workers are all stuck. `strace` shows the syscall. `ss` shows a peer that never sends. Add queue-depth and deadline metrics. A forced restart is a mitigation you record, not the repair.

**Release-only crash.** Suspect undefined behavior, an uninitialized read, a lifetime error, a data race, aliasing, or alignment. Reproduce with symbols and the same optimization level. Sanitizers where they can run. Diff the flags and the ABI against the debug build. Do not "fix" it by shipping `-O0`.

**File-descriptor exhaustion.** `lsof` or `/proc/PID/fd` shows a growing set of sockets or files. The symptom elsewhere is `EMFILE`. The bug is a path that returns without `close`. RAII is the fix. The example opens `/dev/null` and checks the count moves by one and back.

## Pitfalls

- `ldd`, `strace`, and `gdb` on a binary you do not trust, on a production host, without a plan. `strace` stops the process. Say so before you attach.
- Reading a core from a different build and trusting the line numbers.
- Combining ASan and TSan in one binary. They are different builds (T40).
- Declaring a perf result from a machine that was thermal-throttling or swapping.

## In this folder

Built only on Linux.

- `examples/count_fds.cpp` counts `/proc/self/fd` around one extra `open`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).

### Command checklist

```bash
ps -ef
pstree -ap <pid>
top -H -p <pid>
cat /proc/<pid>/status
ls -l /proc/<pid>/fd
free -h
vmstat 1
pmap -x <pid>
cat /proc/<pid>/smaps_rollup
lsof -p <pid>
ss -tanp
ss -lntp
gdb ./app core
strace -ff -tt -T -p <pid>
perf top
perf record -g ./app
```
