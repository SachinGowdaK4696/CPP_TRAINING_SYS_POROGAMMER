# T48 Exercises

## 1. Trace

`top -H` shows one thread of a four-thread process at 99% CPU. `strace -p` on that thread prints no system calls for ten seconds. `perf top` shows a function that compares two `std::string`s in a loop. Which tool was the one that located the hot code, and what did the quiet `strace` already tell you?

## 2. Fix the code

`read_dev_null` opens `/dev/null` and must close it on the failure path and the success path. A later `read` error must not leak the descriptor. `/dev/null` returns zero from `read`. The function returns 0 when that EOF is observed.

```cpp
int read_dev_null() {
  int fd = ::open("/dev/null", O_RDONLY);
  if (fd < 0) return 1;
  char byte = 1;
  if (::read(fd, &byte, 1) < 0) return 1;
  ::close(fd);
  return 0;
}
```

A compiling solution is `../solutions/close_on_every_path.cpp`.

## 3. System question

An on-call engineer wants to `strace -p` the only routing process during market hours because a thread looks stuck. What do you ask them to capture instead if stopping the process is unacceptable, and what evidence do you lose by that choice?
