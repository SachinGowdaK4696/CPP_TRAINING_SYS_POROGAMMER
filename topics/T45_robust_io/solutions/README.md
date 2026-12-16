# T45 Solutions

## 1. Trace

Stopping at the first positive return leaves 40 bytes sent and 60 dropped. `write_all` counts 40, retries the `EINTR` without advancing, then counts 60. All 100 bytes are written, in order. `EINTR` does not mean the previous 40 were revoked.

## 2. Fix the code

See [write_all.cpp](write_all.cpp). The loop adds a positive count to `done` and calls `write` on the remainder. `EINTR` continues. Any other negative return, including `EAGAIN`, stops and returns -1 so a nonblocking caller can wait for readiness instead of spinning.

## 3. System question

The thread spins forever. A zero read stays zero. That core is gone, and the socket and the half-parsed frame are never released. Treat zero as end of stream. If the frame is incomplete, count it as a protocol error and drop it. Then close the descriptor from the connection owner and remove it from `epoll`. Do not retry a zero read.
