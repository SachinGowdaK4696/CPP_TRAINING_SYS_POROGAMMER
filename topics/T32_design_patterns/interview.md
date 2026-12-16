# T32 Interview

## Q1. When is a factory worth more than `std::make_unique<Rail>` at the call site?

**Strong answer.** When the call site should not know the concrete type, because the type is chosen from configuration or from a message id, and the rest of the code only needs `Sensor`. The factory returns `unique_ptr<Sensor>` and owns the `if` or the map. When there is one type and the caller already knows it, `make_unique` at the call site is clearer. A factory of one class is a renaming.

**Weak signal.** "Construction should always be hidden behind a factory for encapsulation."

**Follow-up.** What do you return when the name is unknown?

## Q2. How do you choose between a Strategy object and a `switch`?

**Strong answer.** A `switch` on a closed enum keeps the alternatives in one function and the compiler can warn on a missing case. A strategy object, or a table of functions, wins when the alternatives are plugins loaded at startup or when each alternative carries different data. I do not build a hierarchy for two formulas that are each one line. I also do not leave a `switch` that grows a hundred cases without splitting the table.

**Weak signal.** "The strategy pattern replaces every switch."

**Follow-up.** How does a template policy differ from a virtual strategy?

## Q3. What lifetime bug does Observer add that a direct call does not?

**Strong answer.** The subject stores a callback that may capture a reference to the observer. If the observer is destroyed first, the next publish is undefined. A direct call's lifetime is the stack of the call. I unsubscribe in the observer's destructor, or I store a `weak_ptr` and skip expired observers, and I do not hold the subject's mutex while invoking the list. The example's lambda captures `seen` that outlives `publish` because both are in `main`. That is the happy case, not the general case.

**Weak signal.** "std::function copies the observer, so lifetime is solved." It copies the callable. A reference capture is still a reference.

**Follow-up.** What bound do you put on the subscriber list?

## Q4. Why is an object pool a performance pattern and a correctness pattern?

**Strong answer.** It removes allocation from the steady-state path, and it forces a failure mode when every slot is in use. The failure mode, a null or a drop count, is the correctness part. A pool that silently `new`s when empty is just a cache. I want a fixed capacity, a release path that cannot double-free, and a test that the third acquire on a two-slot pool fails. The pool's memory lives as long as the owner, not as long as a temporary in the acquire function.

**Weak signal.** "A pool is an optimization and it can fall back to the heap."

**Follow-up.** How is this different from a double buffer?

## Q5. You are reviewing a reactor thread that reads a CAN socket and runs the full signal decoder plus a filesystem log before it waits again. What do you split?

**Strong answer.** The reactor should notice readiness and move a bounded amount of data into a fixed queue, then return to the wait. Decoding and logging are work. If they run on the reactor thread they delay the next read and the socket buffer fills. I queue a command, or a frame slot from a pool, to a worker. The queue has a drop counter. This is the same split as epoll plus a worker in T35. A facade can expose `poll_once` to a test without the filesystem.

**Weak signal.** "The reactor pattern means the callback does all the work for that event."

**Follow-up.** How do you test the decoder without a socket?

## Q6. A double buffer is swapped from the writer thread while the reader thread calls `read`. There is no atomic and no mutex. What is the defect, and what is the smallest fix you would accept?

**Strong answer.** The swap and the read are a data race on the front value, and a torn swap can show the reader a half-updated pair if the buffer is larger than a word. I accept a mutex around publish and read when the rate is low, or an atomic index with a release store on publish and an acquire load on read when the buffers themselves are not written while published. I do not accept "swap is one instruction on this CPU". The single-threaded example in this topic is only the layout.

**Weak signal.** "std::swap of two ints is atomic."

**Follow-up.** Which side may the writer touch after publish?
