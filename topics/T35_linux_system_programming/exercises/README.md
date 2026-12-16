# T35 Exercises

These programs are Linux-specific. The CMake target is omitted on other hosts.

## 1. Trace

A pipe's write end is written with two bytes, then `epoll_wait` is called on the read end with `EPOLLIN` and a one-second timeout. What does a return value of 1 mean? What does a return value of 0 mean?

## 2. Fix the code

`fork` a child that writes the byte `z` to a pipe and `_exit`s. The parent reads that byte, closes the ends it does not need, and `waitpid`s. Do not `return` from the child.

```cpp
const pid_t child = fork();
if (child == 0) {
  printf("z");
  return 0;
}
```

The draft writes to stdout, not to a pipe, and returns from the child. A compiling solution is `../solutions/fork_pipe.cpp`.

## 3. System question

A service thread blocks in `read` on a socket and a signal handler logs the socket error with `std::cerr` and then calls `malloc` to queue a retry. What is undefined, and what Linux primitive would you rather wait on so the logging stays in ordinary code?
