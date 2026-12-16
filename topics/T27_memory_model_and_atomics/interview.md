# T27 Interview

## Q1. What is a data race in the C++ memory model?

**Strong answer.** Two conflicting accesses to the same memory location, at least one of them a write, performed by different threads, with no happens-before edge between them, and not both atomic. The behavior is undefined. It is not "a torn value I can live with". The compiler may assume the race does not happen and transform the rest of the function. I remove the race with a mutex or with an atomic and an order I can explain. I do not paper over it with `volatile`.

**Weak signal.** "A data race is when two threads take locks in the wrong order." That is a deadlock, which is a different bug and is not undefined in the same way.

**Follow-up.** Does ThreadSanitizer proving a run clean prove the program is race-free?

## Q2. What does `memory_order_relaxed` guarantee on `fetch_add`?

**Strong answer.** The read-modify-write is atomic: no increment is lost, and the counter does not tear. It does not synchronize-with anything, and it does not order a write to a different object before or after the add. I use it for a statistic. I do not use it for a flag that publishes a buffer. The example total of 2000 is the atomicity guarantee, not a general memory-order proof.

**Weak signal.** "Relaxed is the fast seq_cst. The hardware orders it anyway."

**Follow-up.** Which order do you need on a flag that publishes a non-atomic payload?

## Q3. Why is the payload write placed before the release store, and the payload read after the acquire load?

**Strong answer.** Sequenced-before plus synchronizes-with builds happens-before. The payload write is sequenced before the release store in the writer. The acquire load that observes that store synchronizes with the release. The payload read is sequenced after the acquire in the reader. Transitivity makes the write happen-before the read, so the reader sees 42 and the accesses do not race. Swapping the order in the writer, or reading the payload before a successful acquire, breaks the chain. A relaxed flag would not create synchronizes-with at all.

**Weak signal.** "Atomic bool ready implies the payload is atomic too."

**Follow-up.** What does `seq_cst` add on top of a release/acquire pair?

## Q4. A `compare_exchange_strong` fails. What is in `expected`, and which failure order is illegal?

**Strong answer.** `expected` is updated to the value the atomic actually held, so a retry loop can try again with the new snapshot. I must not assume it is still the value I passed in. The failure memory order cannot be `release` or `acq_rel`, because a failed CAS does not store. `acquire` or `relaxed` is the usual failure order. Weak CAS may fail even when the value matches, so it belongs in a loop. A single check uses strong.

**Weak signal.** "On failure expected is unchanged and the function returns false."

**Follow-up.** Why can two CAS loops still livelock even though each CAS is atomic?

## Q5. You are reviewing a lock-free queue that publishes a node with `memory_order_relaxed` on the pointer store, and the reviewer says x86 will not reorder it. What do you require?

**Strong answer.** I require a release store of the pointer after the node's fields are written, and an acquire load in the consumer before those fields are read. x86's hardware model is not the C++ abstract machine, and the compiler may also reorder non-atomic stores around a relaxed atomic. "It works on my laptop" is not a review argument. If the author cannot draw the happens-before edge, the structure uses a mutex. I do not accept a seq_cst fence next to the relaxed store as decoration unless they can cite the fence pairing they mean.

**Weak signal.** "Add volatile to the node fields and keep the relaxed store."

**Follow-up.** What is the difference between a fence and a release store on the atomic the other thread reads?

## Q6. `seq_cst` is the default and a teammate wants every atomic in the driver downgraded to `relaxed` for a cycle-count win. How do you split the decision?

**Strong answer.** I split by the job each atomic does. A lone counter can be relaxed and should have a comment that says no other data is published through it. A flag, a pointer, or an index that publishes a buffer stays release/acquire or seq_cst until there is a written happens-before argument and a test on a weak architecture or at least a ThreadSanitizer build. I measure the actual hot atomic before changing it. Downgrading the default because seq_cst "is slow" without a profile is how a latent race ships. I also keep the mutex if the critical section touches more than one object and nobody has written the protocol down.

**Weak signal.** "seq_cst is always required for correctness, so I reject every relaxed use." The counter is a real exception, and I say so.

**Follow-up.** How would you document the publication edge so the next edit does not break it?
