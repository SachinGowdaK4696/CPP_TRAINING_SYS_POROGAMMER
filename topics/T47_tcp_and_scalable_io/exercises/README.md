# T47 Exercises

## 1. Trace

A client `send`s 10 bytes and then 10 more without a pause. The server's first `recv` returns 15 bytes. Where is the message boundary, and what must the server store before the next `recv`?

## 2. Fix the code

`send_frame` calls `write` once and returns that count. A frame is only sent when every byte is written. Retry `EINTR`. Return -1 on any other error. A pipe carrying the bytes `frame` must match on the read end.

```cpp
ssize_t send_frame(int fd, const char* data, std::size_t length) {
  return ::write(fd, data, length);
}
```

A compiling solution is `../solutions/framed_write.cpp`.

## 3. System question

An epoll server appends every accepted connection's outbound bytes to a `std::vector` and never stops reading. One client stops `recv`ing. What grows, and what high-water and low-water rule stops it without dropping the connection on the first short write?
