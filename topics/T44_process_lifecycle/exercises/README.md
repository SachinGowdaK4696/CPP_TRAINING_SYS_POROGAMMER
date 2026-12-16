# T44 Exercises

## 1. Trace

A parent `fork`s. The child writes one byte into a page that was private to a `vector` buffer. The parent then reads the same index. Whose write does the parent observe, and what fault did the child's write cause?

## 2. Fix the code

The child calls `exit(1)` when `execlp` fails, and the parent calls `waitpid` once and ignores `EINTR`. The child must `_exit` so it does not flush the parent's `stdio` buffers. The parent must retry `waitpid` while `errno` is `EINTR`, then require a normal exit of 0 from `true`.

```cpp
if (pid == 0) {
  execlp("true", "true", (char*)nullptr);
  exit(1);
}
int status = 0;
waitpid(pid, &status, 0);
```

A compiling solution is `../solutions/exec_child.cpp`.

## 3. System question

A privileged parent opens a listening socket, then `fork`s and `exec`s an unprivileged helper. The helper can `accept` on that socket even though the code never passed it the number. How did the descriptor get there, and what flag closes it across `exec` without a race against another thread?
