# T45 Exercises

## 1. Trace

A blocking socket `write` of 100 bytes returns 40, then the process receives a signal and the next `write` returns -1 with `EINTR`, then a third `write` returns 60. How many bytes are on the wire if the caller stops at the first positive return, and how many if it uses `write_all`?

## 2. Fix the code

`write_all` returns on the first short write and does not retry `EINTR`. It must advance by each positive count, retry when `errno == EINTR`, and return -1 on any other error. A pipe round-trip of the bytes `retry-eintr` must match.

```cpp
ssize_t write_all(int fd, const char* data, std::size_t length) {
  ssize_t n = ::write(fd, data, length);
  if (n < 0) return -1;
  return n;
}
```

A compiling solution is `../solutions/write_all.cpp`.

## 3. System question

A connection thread treats `read == 0` as `EAGAIN` and calls `read` again. The peer has closed. What happens to that thread, and what should the server do with the socket and with any half-parsed frame?
