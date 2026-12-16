# T47 Interview

## Q1. Why does a TCP `recv` of the right size still not mean one message?

**Strong answer.** TCP delivers an ordered byte stream. Segment boundaries are the stack's, not the application's. Two sends can arrive in one `recv`. One send can arrive in two. I frame with a length I have fully received, or with a delimiter I scan for, and I keep the leftover bytes on the connection. A fixed-size `recv` into a struct is a torn read waiting for a different MTU.

**Weak signal.** "Set `TCP_NODELAY` and each `send` becomes one `recv`."

**Follow-up.** Where do the leftover bytes live between `epoll` wakeups?

## Q2. What do TIME_WAIT and CLOSE_WAIT mean, and which one is usually an application bug?

**Strong answer.** TIME_WAIT is the active closer waiting out delayed segments after a finished close. It occupies a 4-tuple for a timeout, often on the order of a minute, and it is part of a correct close. CLOSE_WAIT means we have received the peer's FIN and our fd is still open. A growing set of CLOSE_WAIT sockets means a path that saw `read == 0` and did not `close`. I fix the close. I do not "solve" CLOSE_WAIT with `SO_REUSEADDR`.

**Weak signal.** "Both mean the socket leaked and the kernel is slow to delete it."

**Follow-up.** Which side of the close enters TIME_WAIT?

## Q3. `send` returns 100 of 500 bytes, then -1 with `EAGAIN`. What do you keep, and what do you wait for?

**Strong answer.** I keep the offset 100 on that connection. The first 100 bytes are sent. `EAGAIN` means the socket is nonblocking and the send buffer is full. I arm `EPOLLOUT` and return to the event loop. On the next wakeup I `send` from offset 100. I do not close, and I do not spin. If this is a blocking socket, `EAGAIN` should not appear. `EINTR` is a retry of the same offset, not a reason to rewind to zero.

**Weak signal.** "A short `send` failed. Close the connection and resend the whole 500 bytes."

**Follow-up.** What application bug does resending the whole buffer create if the first 100 bytes were already accepted?

## Q4. Compare `select`, `poll`, and `epoll` for a few thousand descriptors.

**Strong answer.** `select` is portable and hits `FD_SETSIZE` on common Unix implementations, and the sets are rebuilt each call. `poll` removes that cap and still walks the whole array, so the cost tracks the number of fds you pass in. `epoll` registers the set once and returns the ready subset, which is why it is the Linux tool for a large idle set. I use level-triggered until I have a tested drain-until-`EAGAIN` path. None of them reads the bytes for me.

**Weak signal.** "`epoll` is just faster `select` and it queues the data."

**Follow-up.** What extra mistake does edge-triggered mode punish if the socket is left blocking?

## Q5. How do you structure a service that should hold thousands of connections?

**Strong answer.** Nonblocking sockets, an `epoll` loop, and connection objects that own the fd, the parser, and the outbound buffer. Expensive work goes to a bounded pool. When outbound data passes a high-water mark I stop reading that connection so a slow client cannot grow RAM without bound. I cap accepts, set deadlines, and export active connections, queue depth, errors, and p50/p95/p99. Shutdown stops the listener, then closes or drains by a written policy. One thread per connection will context-switch itself to death while most threads sleep.

**Weak signal.** "`std::thread` per `accept`. The kernel schedules them."

**Follow-up.** What do you stop doing inside the epoll thread the moment a request needs disk?

## Q6. `ss` shows hundreds of sockets in CLOSE_WAIT on the server. Where do you look in the code?

**Strong answer.** I look for the read loop that does not treat zero as EOF, and for every error path that returns without destroying the connection object. The peer already closed. Our `close` never ran, so the fd stays and epoll may keep reporting it. I also check a half-close where we `shutdown` the write side and then forget the read side. The metric I add is the count of connections in the "peer closed" state for more than one loop iteration. The fix is RAII close on that transition, plus a test that the peer's `close` results in our `close`.

**Weak signal.** "Raise `somaxconn` and set `SO_REUSEADDR` on the listener."

**Follow-up.** How do you distinguish this from a pile of TIME_WAIT on the client port range?
