# T47 Solutions

## 1. Trace

TCP did not keep the two `send`s apart. The first `recv` holds the entire first message and half of the second. The server stores those five leftover bytes on the connection. The next `recv` appends to them. A length prefix or a delimiter is what finds the boundary. The 15-byte return is not two messages and it is not an error.

## 2. Fix the code

See [framed_write.cpp](framed_write.cpp). The loop advances by each positive count and retries `EINTR`. The pipe test requires the full five bytes, so a short write would fail the program instead of looking like success.

## 3. System question

The `vector` of unsent bytes grows without a bound, and the read side keeps adding work the client will not take. When the outbound buffer crosses a high-water mark, remove `EPOLLIN` for that fd or stop reading it. Keep `EPOLLOUT` armed. When a drain brings the buffer under the low-water mark, allow reads again. The connection stays up. The memory does not track the slowest client.
