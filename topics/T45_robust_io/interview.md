# T45 Interview

## Q1. Why is one `write` not enough to send a buffer?

**Strong answer.** POSIX allows `write` and `read` to return a short count. The return value is how many bytes moved. The rest of the buffer is still the caller's. I loop, advancing the pointer by the positive count, until the length is done or a real error occurs. A socket, a pipe under a signal, and a nonblocking fd all produce short counts in practice. I do not special-case "it worked on my pipe".

**Weak signal.** "`write` either sends everything or returns -1."

**Follow-up.** What do you do when `write` returns zero and the remaining length is not zero?

## Q2. What is the difference between `EINTR` and `EAGAIN`?

**Strong answer.** `EINTR` means a signal interrupted a blocking call before it finished. I retry that call unless the process is shutting down. `EAGAIN` or `EWOULDBLOCK` means the descriptor is nonblocking and the kernel would have slept. I wait for readiness and then retry. Spinning on `EAGAIN` burns a core. Treating `EAGAIN` as a fatal close drops a live connection that was only momentarily full.

**Weak signal.** "Both mean try again immediately in a tight loop."

**Follow-up.** On which descriptor mode can a `read` sleep instead of returning `EAGAIN`?

## Q3. `read` returns 0. What does that mean on a file, a pipe, and a TCP socket?

**Strong answer.** On a regular file and on a pipe it is end of file. On a pipe that specifically means every write end is closed. On a TCP stream it is an orderly peer shutdown: the peer called `shutdown` or `close`, and the data already queued was delivered. It is not `ECONNRESET`. I stop reading, I still may write if I have not closed my side, and I then close according to the protocol. A zero read in the middle of a framed message is a truncated frame, which I reject.

**Weak signal.** "Zero means a timeout. Call `read` again."

**Follow-up.** How does that differ from `read` returning -1 with `EINTR`?

## Q4. A helper does `n = write(fd, buf, len); if (n > 0) return;` and the peer sometimes sees a partial header. What is the bug?

**Strong answer.** A positive `n` smaller than `len` discarded the tail. The next message is appended to an unfinished one, so the peer parses a torn header. I replace it with `write_all`, and I surface -1 to the caller with `errno` intact. If the fd is nonblocking I do not hide `EAGAIN` inside `write_all`. The event loop keeps the unsent offset on the connection object and arms `EPOLLOUT`.

**Weak signal.** "Check `n != -1` and ignore the count. The kernel finishes the rest."

**Follow-up.** Where do you store the unsent offset so a later `EPOLLOUT` can resume?

## Q5. You are adding nonblocking sockets to a thread that currently blocks in `read`. What stays in the thread, and what moves?

**Strong answer.** The thread becomes an event loop: `epoll` or `poll`, nonblocking fds, and a per-connection buffer. `write_all` of a large response does not run to completion inside the callback if it would block. I record the offset and wait for `EPOLLOUT`. CPU work and disk calls go to a bounded pool so the loop thread stays in `epoll_wait` (T47). Blocking `read` of one client stalls every other client on that thread. That is the bug the change exists to remove.

**Weak signal.** "Set `O_NONBLOCK` and keep the same `read` loop. `EAGAIN` can be ignored."

**Follow-up.** Why is level-triggered epoll the default until the drain-until-`EAGAIN` path is tested?

## Q6. Who closes the descriptor when `write_all` returns -1?

**Strong answer.** The owner does, on every path, including this one. `write_all` does not close. It does not know whether the fd is a socket the server must keep, or a pipe end it borrowed. RAII around the owner closes it when the connection object dies. I also set close-on-exec at creation so a later `fork`/`exec` cannot inherit a half-failed connection (T44). A leaked fd after an error is how a process hits `RLIMIT_NOFILE` six hours later.

**Weak signal.** "`write_all` closes on error so the caller cannot forget."

**Follow-up.** What extra check do you want on `close` of a file you just wrote, and why do you still not leak if `close` fails?
