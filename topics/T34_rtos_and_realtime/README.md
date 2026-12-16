# T34 RTOS and real-time design

## Outcome

You can explain why a high-priority task can wait while a medium-priority task runs, and what priority inheritance changes. You can state a deadline in terms of worst-case execution time and jitter, and you can say what a watchdog must see. You can keep an ISR-shaped function free of allocation and free of blocking calls. The scheduler here is a few lines of host code so the outcome does not depend on `SCHED_FIFO` permissions.

## Why it matters on a system

A control loop that usually finishes in 200 µs and sometimes finishes in 5 ms is late, even if the average looks fine. The rare path is the one that holds a lock the fast path needs, or the one that allocates. A lead asks for the worst case, the priority order, and what happens when the watchdog is not kicked. "It is real-time because we use an RTOS" is not an answer.

## The rule

A **preemptive priority scheduler** runs the ready task with the highest priority. If the highest task blocks, the next ready task runs. **Priority inversion** is the case where a high-priority task is blocked on a lock a low-priority task holds, and a medium-priority task is ready and outranks the low task. The medium task runs. The high task waits for the medium task even though it does not share the lock. **Priority inheritance** raises the lock holder to the priority of the highest waiter for the duration of the critical section, so the low task runs instead of the medium one and releases the lock. Inheritance is not a substitute for short critical sections.

The host simulator in `examples/priority_inversion.cpp` encodes that choice directly. It does not call the kernel scheduler. On a real RTOS the same story is a mutex attribute (`PTHREAD_PRIO_INHERIT` on POSIX) plus a priority configuration. Those calls need a real-time scheduling policy and, on Linux, often `CAP_SYS_NICE`. The logic is the thing to learn first.

**WCET** (worst-case execution time) is the longest execution of the task on the path you claim, not the average. **Jitter** is the variation in when the task actually starts or finishes. A period of 1 ms with 100 µs of jitter is a different contract from a period of 1 ms with 2 ms of jitter. Measuring a few runs on an idle laptop is not a WCET.

**Watchdog.** Hardware or a supervisor task expects a kick within a bound. If the kick stops, the system resets or enters a safe state. Kicking in a timer interrupt that runs even when the control task is stuck hides the fault. Kick from the path that must be alive, after it has done the work.

**Bounded allocation.** The steady-state path does not call the heap. Startup allocates the pools. An ISR does not allocate and does not take a mutex the task might hold. The ISR publishes a flag or a slot index. `examples/watchdog_and_isr.cpp` uses an atomic store as the ISR stand-in. A host thread is still not an ISR. The budget is.

**Deadline miss.** Count it. Do not catch up by running the task back-to-back until the average is repaired if the actuator cannot accept a burst. The safe policy is application-specific and it has to be explicit.

## Pitfalls

- Inheritance with nested locks still deadlocks if the order is inconsistent. Inheritance is not lock ordering (T25, T28).
- A watchdog kicked from the idle hook.
- WCET that ignores cache misses, bus contention, and the rare error path.
- `SCHED_FIFO` on a machine where a spinning high-priority thread never yields and you cannot get a shell back. Use a lab image, a timeout, and a priority below the one that keeps the machine administrable.
- Treating the host simulator as a proof of the kernel's scheduler. It is a model of the inversion scenario only.

## In this folder

- `examples/priority_inversion.cpp` reports that the medium task runs while the high task is blocked unless inheritance boosts the low task.
- `examples/watchdog_and_isr.cpp` kicks a watchdog before the limit and publishes an ISR flag with a release store. The ISR function does not allocate.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
