# T31 Interview

## Q1. What does PIMPL change for a client of the header, and what does it cost?

**Strong answer.** The client does not see the private members or the headers those members need, so a change to the implementation does not force a client rebuild and does not leak the device API into every includer. The cost is a heap allocation, an extra pointer chase, and a destructor that must be defined in the `.cpp` where the impl type is complete. I do not use it for a trivial aggregate that should stay in a register, or for an object constructed on a hot path that cannot allocate.

**Weak signal.** "PIMPL is just a unique_ptr and it makes the class faster."

**Follow-up.** Why is `~Device() = default` in the header a bug if `Impl` is incomplete there?

## Q2. What does NVI put in the public function that a public virtual does not guarantee?

**Strong answer.** One place for the steps every override must honor: a precondition, a lock, a log, a bounds check. The override is private and cannot be called by a client who skips those steps. A public virtual lets the derived class replace the whole behavior, including the check. I use NVI when there is a real wrapper policy. I do not add it as ceremony around a single trivial getter.

**Weak signal.** "NVI means the function is not virtual, so there is no customization."

**Follow-up.** Who can still call the private virtual?

## Q3. A `Sampler` constructs a `FileLog` inside `sample()`. What principle does that break, and what do you pass instead?

**Strong answer.** The sampler depends on a concrete detail and cannot be tested without the filesystem. Dependency inversion says the sampler depends on a `Log` abstraction and the caller injects the concrete log. I pass `Log&` when the caller owns the log and the sampler does not outlive it. I pass `unique_ptr<Log>` only when the sampler should own it. I do not inject a `shared_ptr` by default.

**Weak signal.** "Singletons make the log available without parameters, so the dependency is solved."

**Follow-up.** How does a unit test replace `FileLog`?

## Q4. Which SOLID question stops a frame decoder from also opening the CAN socket?

**Strong answer.** Single responsibility. The decoder has one reason to change: the signal layout. The socket has another: the transport. Combining them means a layout tweak is a transport review, and a test of the decoder needs a socket. I pass bytes, or a `Frame`, into the decoder. The socket lives in the layer above or below. Open/closed is the follow-on question if the set of decoders grows.

**Weak signal.** "That violates Liskov." Liskov is about substitutable derived types, not about a class doing two jobs.

**Follow-up.** When is a switch on a message id the right closed design?

## Q5. You are reviewing an event callback list that the socket thread invokes while holding the socket lock, and a callback tries to send on the same socket. What do you change?

**Strong answer.** I do not hold the lock across the callback. I copy the bytes or the list of callbacks I need, drop the lock, then call out. Otherwise the callback deadlocks or re-enters the transport. The event is a notification, not an invitation to run arbitrary work on the I/O thread. If the callback must be bounded, I queue a command to a worker with a fixed capacity and a drop counter. That is the layering: the reactor detects readiness, the worker does the policy.

**Weak signal.** "Callbacks are the architecture, so they should run immediately under the lock."

**Follow-up.** How does this relate to a data-oriented loop that pulls frames itself?

## Q6. A data-oriented proposal replaces a sensor hierarchy with one `vector` of samples and a parallel `vector` of ids. What do you keep from the old design?

**Strong answer.** I keep the invariants the hierarchy was enforcing: an id maps to one scale, a sample is only read after it is valid, and the hot loop does not allocate. I put those checks at the boundary where bytes become samples. I drop virtual calls in the scan if the scan is a loop over plain data. I do not drop the tests, and I do not let every translation unit poke the vectors. The layout is an implementation of a small interface. Data-oriented does not mean global arrays.

**Weak signal.** "Objects are slow, so the vectors should be public and unchecked."

**Follow-up.** How would you test the scale table without constructing the whole driver?
