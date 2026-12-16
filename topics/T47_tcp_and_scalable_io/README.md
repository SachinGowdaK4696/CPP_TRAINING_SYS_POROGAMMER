# T47 TCP and scalable I/O

## Outcome

You can say what TCP preserves and what it does not. You can explain `TIME_WAIT` and `CLOSE_WAIT` from the side that still has work to do. You can compare `select`, `poll`, and `epoll`, and you can sketch a server that stays up with thousands of idle connections without a thread per connection.

## Why it matters on a system

A byte-stream parser that assumes one `recv` is one request will merge two requests and split a third. A process full of `CLOSE_WAIT` sockets is an application that saw the peer's FIN and never called `close`. A thread per connection falls over when the idle set is large and the stack is not. A lead wants the framing, the state machine, and the bound.

## The rule

TCP is a reliable, ordered **byte stream**. It does not keep your message boundaries. You frame: a length prefix, a delimiter, or a fixed header whose length you trust only after you have that many bytes (T45).

The handshake is SYN, SYN-ACK, ACK. A close is a FIN/ACK exchange. A RST aborts. **Flow control** is the receiver's window. **Congestion control** is the sender reacting to the path. You observe both as a `write` that blocks or returns a short count. You do not reimplement them in user space.

**TIME_WAIT** is the state of the side that sent the first FIN, after the close completes, long enough that delayed segments cannot be accepted as part of a new connection on the same 4-tuple, and long enough to retransmit the final ACK. It is not a leak by itself. A client that connects and closes in a tight loop can fill a port range with TIME_WAIT. Reuse policy (`SO_REUSEADDR`, and on some stacks `SO_REUSEPORT`) is a deliberate choice with its own failure mode, not a default to sprinkle on a bind.

**CLOSE_WAIT** means the peer has FINed and this process has not closed its side. A socket that sits there is an application bug: the read that returned zero was ignored, or the close is on a path an error skipped. The kernel will not close it for you while the fd is open.

`getaddrinfo` is how you resolve a name without hard-coding IPv4. The example uses `INADDR_LOOPBACK` and port 0 so it stays on this machine and does not need DNS.

**select** rebuilds an `fd_set` and, on many implementations, cannot name a descriptor at or above `FD_SETSIZE`. **poll** takes an array and has no fixed small cap, and it still scans the whole array. **epoll** is Linux's readiness interface for a large set. Level-triggered reports "still readable". Edge-triggered reports the transition and requires you to drain until `EAGAIN` (T35). Start level-triggered.

A server for many connections:

- Nonblocking sockets and one or a few `epoll` loops. Not a thread blocked in `read` per idle client.
- Per-connection state: the parse buffer, the unsent output, deadlines, and the lifecycle. The fd is owned there.
- A bounded pool for CPU or disk work. The loop thread does not call a slow filesystem.
- Backpressure: when the output buffer passes a high-water mark, stop reading. Resume below the low-water mark.
- Timeouts, a cap on connections, and metrics for accepts, active fds, queue depth, errors, and latency percentiles.
- A shutdown that stops accepting, finishes or drops in-flight work on purpose, and `close`s.

The example is one localhost echo of four bytes with `write_all` / `read_all`. It is the I/O loop, not the thousand-connection design. Every return is checked, and the sockets have a two-second timeout so a bug fails the process.

## Pitfalls

- `SO_REUSEADDR` as a cure for CLOSE_WAIT. It does not close the socket you forgot.
- Assuming a `recv` of a 100-byte buffer is one application message.
- Edge-triggered `epoll` plus a blocking socket. One short read and you never get another notification.
- Unbounded output buffers "so we never drop". That is how a slow client takes the process down.

## In this folder

Built only on Linux.

- `examples/tcp_echo.cpp` listens on `127.0.0.1` port 0, accepts one client, and echoes four bytes.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
