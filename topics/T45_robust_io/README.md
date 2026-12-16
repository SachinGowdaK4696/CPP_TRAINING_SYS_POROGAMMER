# T45 Robust I/O

## Outcome

You can finish a logical write that the kernel delivered in pieces. You can tell `EINTR` from `EAGAIN`, and you can say what a zero-length `read` means on a pipe, a file, and a stream socket. You leave nonblocking descriptors to a readiness loop instead of spinning inside `write_all`.

## Why it matters on a system

A socket `write` of 4096 bytes is allowed to return 512. The rest was not sent. Code that treats a short count as success drops the tail of a frame and then parses the next request against the leftover bytes. A lead wants the loop, the errno policy, and the owner of the descriptor on the error path.

## The rule

`read` and `write` may transfer fewer bytes than requested. That is defined, not an error. Loop until the count you promised is done, until a stream ends, or until an error you do not retry.

```cpp
ssize_t write_all(int fd, const char* data, std::size_t length) {
  std::size_t done = 0;
  while (done < length) {
    const ssize_t n = ::write(fd, data + done, length - done);
    if (n > 0) {
      done += static_cast<std::size_t>(n);
      continue;
    }
    if (n < 0 && errno == EINTR) {
      continue;
    }
    return -1;
  }
  return static_cast<ssize_t>(done);
}
```

**EINTR** means a signal arrived before the call finished. Retry the same call if the signal was not a shutdown request. **EAGAIN** and **EWOULDBLOCK** mean a nonblocking descriptor would have slept. Do not spin. Wait until `poll` or `epoll` says the descriptor is ready, then try again. A blocking descriptor does not return `EAGAIN` for "no data yet". It sleeps.

A `read` of zero on a pipe or a FIFO is EOF: the write end is closed. On a regular file it is EOF. On a stream socket it is an orderly shutdown by the peer, not a reset. A `write` of a positive length that returns zero is not progress. This course treats it as failure so the loop cannot spin.

A system call is the transition into the kernel. `read` is one. `std::fstream::read` is a library call that may issue several, and it may also buffer. Checking `errno` is meaningful immediately after the failed system call. A later library call overwrites it.

Blocking I/O sleeps the calling thread. Nonblocking I/O returns. The thread stays available for other descriptors. Close-on-exec and a single owner for each descriptor are part of the same function: every path either transfers the fd or closes it (T44, T07).

## Pitfalls

- Retrying every error, including `EPIPE` and `EBADF`. Only `EINTR` is the automatic retry in `write_all`.
- Folding `EAGAIN` into that retry. A nonblocking socket then becomes a busy loop.
- Treating `read() == 0` as "try again" on a socket. The peer has finished. Further reads stay at zero.
- Ignoring a short `write` because "pipes under 4 KB are atomic". Atomicity of a small pipe write is a separate rule. A socket is not a pipe, and a signal can still shorten a blocking write.

## In this folder

Built only on Linux.

- `examples/write_all_pipe.cpp` writes a short buffer through a pipe and reads it back with the matching loop.
- `examples/nonblocking_read.cpp` reads an empty nonblocking pipe and requires `EAGAIN`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
