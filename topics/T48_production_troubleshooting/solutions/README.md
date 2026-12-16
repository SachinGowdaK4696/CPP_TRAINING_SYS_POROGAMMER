# T48 Solutions

## 1. Trace

`perf top` located the compare loop. A silent `strace` already said the thread is not blocked in the kernel and is not failing a system call. The burn is user space. `gdb` would show the same stack if you can interrupt the process. Adding threads does not shrink a compare loop.

## 2. Fix the code

See [close_on_every_path.cpp](close_on_every_path.cpp). The descriptor lives in an object whose destructor closes it. The `read` error path and the open-failure path both leave no fd behind. Returning the raw number out of that function would close it in the destructor and hand the caller a stale index, so the function returns a status instead.

## 3. System question

Ask for a sample that does not stop the process for a long time: a short `perf record`, or a gdb `thread apply all bt` if a brief stop is allowed, plus existing metrics and `ss` if the socket state is the question. You lose the exact syscall arguments and `errno` timeline that `strace` would have printed. You keep the stacks and the CPU attribution. Attach `strace` when the incident commander accepts a stall, not as the first reflex on the only live process.
