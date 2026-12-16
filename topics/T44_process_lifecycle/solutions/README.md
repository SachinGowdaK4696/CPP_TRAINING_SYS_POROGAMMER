# T44 Solutions

## 1. Trace

The parent still sees its own byte. Copy-on-write gives the child a private page on the write. The parent keeps the original page. The child's write is a minor fault: no disk I/O, just a new frame and a page-table update. A later write by the parent faults the parent's side the same way if it was still sharing the original.

## 2. Fix the code

See [exec_child.cpp](exec_child.cpp). `execlp` returns only on failure, and the child then `_exit`s with 127. The parent loops on `EINTR` and accepts only `WIFEXITED` with status 0, which is what `true` produces when the exec succeeds.

## 3. System question

`fork` duplicated the descriptor table, and `execve` keeps descriptors that are not close-on-exec. The helper inherited the listening socket. Create it with `SOCK_CLOEXEC` or `O_CLOEXEC`. A follow-up `fcntl` to set `FD_CLOEXEC` races with an `exec` in another thread. `F_DUPFD_CLOEXEC` is the matching dup.
