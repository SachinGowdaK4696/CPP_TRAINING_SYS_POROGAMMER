# T50 Lead design and leadership

## Outcome

You can walk four designs a lead is expected to structure: a bounded logger, a TCP service, a shared-memory channel, and a monitoring agent. You can run a production incident in an order that preserves evidence. You can review a change for ownership, shutdown, and operability. You can answer a behavioral question with your own project, in STAR form, without borrowing someone else's work.

## Why it matters on a system

The implementation topics already contain the pieces: RAII join, a bounded queue, partial I/O, epoll, shared-memory publication, and a latency percentile. The lead question is whether you assemble them under a constraint, and whether you can tell a client what failed without inventing a number. This topic is that assembly. The logger example is the one piece that has to run.

## The rule

A design answer has this order. Requirements and the constraint you refuse to drop. A load estimate, even a rough one. Components and the direction of the bytes. The process and thread model. Ownership, synchronization, and the failure path. Backpressure, observability, and security. The trade-off, and the test that would falsify the choice.

**Logger.** Application threads enqueue a fixed-size record. A worker drains and writes. The queue has a capacity. When it is full the policy is explicit: block, drop low severity, sample, or fall back to a synchronous write. Disk-full, short writes, rotation, and shutdown are part of the design. Shutdown wakes the worker, drains or drops by policy, and joins. Metrics: depth, drops, write latency. The example holds the worker, fills a capacity of 4, drops the rest, then releases and joins. Steady-state `submit` copies into a slot. It does not allocate.

**TCP service.** A nonblocking listener and an epoll loop (T47). Connection state owns the parser, the session, the output queue, and the deadline. CPU work goes to a bounded pool. A high-water mark pauses reads. Failures you name up front: short I/O, peer close, reset, timeout, `EMFILE`, overload, shutdown. Metrics include p50, p95, and p99.

**Shared memory.** A versioned layout, a stated producer/consumer count, a full/empty rule, and either a process-shared mutex or a lock-free protocol you can explain (T46). A crash mid-update has a recovery step. The lock does not make a two-store update atomic.

**Monitoring agent.** Sample CPU, memory, threads, fds, socket states, queue depth, and a health bit. Export on a different queue from the sample, so a slow metrics backend cannot block the real-time thread. Bound that queue and count drops. Least privilege for the process. A versioned config, a health check, and structured logs that do not contain secrets.

**Incident.** Stabilize: impact, scope, who is doing what. Observe: logs, metrics, cores, versions, and the thing a restart would destroy. Hypothesize: defect, config, dependency, resource limit, or infrastructure. Mitigate with a rollback, a drain, or a restart only after the risk is stated. Root-cause with a reproduction. Prevent with a test, an alert, and a runbook. Stopping at the first restarted pod is how the same page fires next week.

**Review.** Ownership is visible. Errors close what they opened. Shared mutable data names its mutex. The hot path does not block the world on I/O. The container matches the access pattern. Logs have a bound and no secrets. Tests cover the failure and the shutdown. The change can be deployed and rolled back.

**STAR.** Situation, task, action, result. The result is a number you measured: a latency percentile, a crash rate, a recovery time. The action is what you did, separately from what the team did. This course does not supply a fictional incident for you to memorize. Use a project you owned.

## Pitfalls

- An unbounded log queue "so we never lose a line". The process loses all of them when memory runs out.
- Claiming a `shared_ptr` graph is a design. It is an ownership choice that still needs a cycle story.
- A STAR answer whose result is "we improved performance" with no before and after.
- Review comments that are style-only while a destructor detaches a thread.

## In this folder

- `examples/bounded_logger.cpp` fills a 4-slot queue while the worker is held, drops the overflow, then drains and joins.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).

The seven-day schedule that ties these topics to the rest of the course is [docs/seven-day-plan.md](../../docs/seven-day-plan.md). The question index is [docs/interview-question-bank.md](../../docs/interview-question-bank.md).
