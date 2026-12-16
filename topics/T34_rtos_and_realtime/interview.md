# T34 Interview

## Q1. What is priority inversion, and what does inheritance change?

**Strong answer.** A high-priority task is blocked on a resource a low-priority task holds, and a medium-priority task runs because it outranks the holder. The high task waits for the medium task. Inheritance raises the holder to the waiter's priority so the holder runs, finishes the critical section, and drops back. The medium task does not cut in. Inheritance does not shorten the critical section and it does not fix a lock-order deadlock.

**Weak signal.** "Inversion means the scheduler ran the wrong priority because of a bug in the RTOS."

**Follow-up.** Why is the example a model instead of three `SCHED_FIFO` threads?

## Q2. Why is an average execution time the wrong number for a deadline?

**Strong answer.** The deadline cares about the worst case that still has to meet it, and about the jitter of the start time. An average hides the path that takes the lock, misses the cache, or handles the fault. WCET is that bound, and it is only meaningful for a specified path and a specified processor state. I quote a measurement as a measurement, with the build and the load, and I do not label it WCET unless the method supports that claim.

**Weak signal.** "We ran it a thousand times and the average is under the deadline, so the system is real-time."

**Follow-up.** What is jitter?

## Q3. Where must a watchdog be kicked, and where must it not be kicked?

**Strong answer.** Kick it from the task whose liveness the reset is supposed to protect, after that task has made progress. Do not kick it from a periodic interrupt that runs even when the task is wedged, and do not kick it at the start of the task before the work. If the limit is three ticks, two ticks and a kick stay alive, and three ticks without a kick trip. The policy after a trip is a reset or a safe state, not a log line nobody reads.

**Weak signal.** "Kick the watchdog in a timer so it never resets the board."

**Follow-up.** What does a trip mean for an actuator that is currently energized?

## Q4. What work is acceptable in an ISR-shaped function?

**Strong answer.** Bounded stores into memory that already exists: a flag, a counter with a defined atomicity story, an index into a preallocated ring. No heap, no blocking lock, no `printf`, no unbounded loop. The task does the decode. The example's `isr_note` only release-stores an atomic. Calling it from `main` lets the host run the test. It does not make `main` an interrupt context, and I would still reject a `vector::push_back` in that function on review.

**Weak signal.** "An ISR can take a mutex if the critical section is short."

**Follow-up.** What happens if the ISR waits for a mutex the task holds?

## Q5. You are reviewing a 1 ms task that allocates a string on the error path only. The author says the error path is rare so it is not part of WCET. What do you say?

**Strong answer.** If the error path can run inside the period, it is part of the worst case, and the allocator's worst case is what counts, not the rare-path average. I want the error path to use a preallocated buffer and a fault counter. If the allocation is truly outside the deadline (a worker at a lower priority, after the actuator update has been published), say that split explicitly. "Rare" is not a schedulability argument.

**Weak signal.** "The happy path is the WCET."

**Follow-up.** How do you bound the queue between the 1 ms task and that worker?

## Q6. A high-priority thread on Linux is `SCHED_FIFO` and spins when a sensor is late. What operational limit do you put on that, beyond the algorithm?

**Strong answer.** A FIFO thread that does not block runs until it yields, sleeps, or blocks, and it can starve lower priorities, including the shell and the disk. I set a priority that leaves a recovery path, I bound the spin with a timeout that faults the sensor instead of spinning the core, and I do not test this on a machine I cannot reset. Priority inheritance on the mutex is a separate setting from the scheduling policy. The lab image and the permissions (`CAP_SYS_NICE` or an rlimit) are part of the design. The simulator in this topic is how I explain the inversion without taking those risks.

**Weak signal.** "SCHED_FIFO means the OS makes the code real-time and safe."

**Follow-up.** What would you measure to show jitter rather than average latency?
