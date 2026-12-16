# T50 Interview

## Q1. What must a logging design define for the moment the disk is slower than the producers?

**Strong answer.** The bound, and the policy when the bound is hit. Block, drop below a severity, sample, or write synchronously on an emergency path. I also define flush versus `fsync`, what a short write does, how rotation interacts with the writer thread, and how shutdown drains. Drops are counted. I do not let the queue allocate a new node per line. The example in this topic drops while the worker is held, then joins. That is the policy under test.

**Weak signal.** "Use a lock-free queue of `std::string` so logging cannot block."

**Follow-up.** Which threads are allowed to block on the log mutex, and which are not?

## Q2. Why must the epoll thread of a TCP service stay out of the filesystem?

**Strong answer.** The loop is the scheduler for every connection on that thread. A stall in `write` of a log file or a database call stalls accepts and reads for all of them. I hand the slow work to a bounded pool and I keep the loop in `epoll_wait` plus nonblocking socket calls. If the pool is full, the connection feels backpressure instead of creating another thread. Latency percentiles and queue depth tell me whether the split is working.

**Weak signal.** "The epoll thread can do the disk write. It is one syscall."

**Follow-up.** What happens to accept latency when that syscall waits on a saturated disk?

## Q3. Two processes share a ring and the producer is killed mid-update. What did you specify in advance?

**Strong answer.** A versioned header, who may produce, and which store publishes a slot. Recovery is either "drop the segment and rebuild" or "validate and repair", and I wrote which one. A process-shared robust mutex can report the dead owner. It cannot invent the bytes the producer did not store. A sequence published with a release store makes a torn slot detectable. I test by killing the producer, not by reasoning that the lock makes the update atomic.

**Weak signal.** "Shared memory plus a mutex is crash-safe because the lock unlocks on process exit."

**Follow-up.** What do you do with messages the consumer had not acknowledged?

## Q4. The metrics backend stalls. How does the monitoring agent avoid stalling the control thread?

**Strong answer.** The control thread, or the sampler, pushes a fixed-size sample into a bounded queue and returns. A different thread exports. When the queue is full the sample is dropped and counted. The exporter's socket timeout cannot hold the sampler's lock. I also keep the agent's privileges to what it must read, and I keep secrets out of the samples. Health is a separate cheap check so a stuck exporter does not look like a stuck controller.

**Weak signal.** "Call the metrics HTTP client inline. It usually returns in a millisecond."

**Follow-up.** What metric tells you the drop policy is firing before someone notices missing graphs?

## Q5. You are the technical lead on a production incident. What is the order of operations?

**Strong answer.** Stabilize: who is affected, how badly, and who is incident lead. Observe: preserve cores, thread dumps, versions, and metrics before a restart deletes them. Hypothesize across code, config, dependency, resource limit, and infrastructure, and say which evidence would rule each out. Mitigate with a rollback or a drain whose risk is stated. Find the cause with a reproduction. Prevent with a regression test, an alert, and a one-page runbook. I do not stop at "we restarted and it recovered".

**Weak signal.** "Restart everything, then write a timeline if anyone asks."

**Follow-up.** What evidence does a restart destroy that you cannot get back from the new process?

## Q6. How do you answer "tell me about a performance improvement" without inventing one?

**Strong answer.** I use a change I actually made. Situation and task in a few sentences, then the action that was mine rather than the team's, then a result with a before and after: p99, CPU, RSS, or recovery time, on a named build and workload. If I did not measure, I say what I would measure and I do not borrow a number. I also say what I chose not to do, such as a lock-free rewrite that the profile did not justify. A disagreement or a mentoring story uses the same shape. I do not claim the design another person wrote.

**Weak signal.** "We made it faster and the customer was happy."

**Follow-up.** What would you put in the review notes so the next person can see the trade-off you accepted?
