# T23 Interview

## Q1. Why are `Sensor<Rail>` and `Sensor<Temp>` not one polymorphic type?

**Strong answer.** Each base is a different class template instantiation. There is no common vtable and no `Sensor*` that can point at both. The `read` call is a static call through a `static_cast` to the derived type. That is static polymorphism. If I need a heterogeneous list, I add a separate abstract interface or I type-erase the operation I actually need. I do not pretend CRTP replaced virtual functions for runtime dispatch.

**Weak signal.** "CRTP is a virtual call the compiler always inlines."

**Follow-up.** What fails if `Rail` inherits `Sensor<Temp>`?

## Q2. What does a policy template parameter buy you that a virtual `accept()` does not, and what does it cost?

**Strong answer.** The policy is compiled into `Gate<Positive>`. `allow` can inline `Positive::accept`, and a `Gate<Positive>` does not carry a vtable pointer for that choice. The cost is code per policy, a header-only implementation, and no way to switch policy at runtime without a different object type. A virtual `accept` is one `Gate` type and an indirect call, switchable per object. I use a policy when the behavior is selected by the build or by the type of the subsystem. I use virtual when the behavior is selected by configuration loaded at startup into one container.

**Weak signal.** "Policies are always faster, so virtual is obsolete."

**Follow-up.** How do you unit-test `Gate` without a hardware policy?

## Q3. What is instantiated when you construct `Call` with two different lambdas?

**Strong answer.** Two `Model<Lambda>` classes, each with an `invoke` override, and two heap allocations via `make_unique` in this teaching implementation. The `Call` object the caller sees is one type. That is type erasure. `std::function` does the same job and may avoid the heap for a small lambda. I do not write `Call` in production when `std::function` matches the signature. I do write a dedicated erasure when I need `serialize` plus `reset` and I do not want a pile of `std::function` members.

**Weak signal.** "Type erasure means the compiler forgets the type and there is no generated code per lambda."

**Follow-up.** Why is this `Call` move-only, while `std::function` is copyable?

## Q4. An expression template `Add` stores `const L&` and `const R&`. A function returns `add(a, b)` by value and the caller indexes it after `a` and `b` are gone. What is the bug?

**Strong answer.** `Add` does not own the operands. Returning it extends the life of the `Add` temporary's members only as references to objects that already died when the callee returned. Indexing is undefined. The expression must be evaluated in the full-expression that still has `a` and `b`, or `Add` must own copies and accept that cost. This is the lifetime trap hidden behind the syntax `a + b`. I would not return a lazy expression from a public API without an owning type.

**Weak signal.** "The expression template copied the arrays, so the return is safe."

**Follow-up.** What compile-time cost shows up as expressions get nested?

## Q5. You are reviewing a 1 ms control loop that calls through `std::function<void(const Sample&)>` stored in a vector of listeners. The profiler says the indirect call is not the hotspot. What do you change, and what do you leave?

**Strong answer.** I leave the type erasure if the listeners are genuinely heterogeneous and the call is not the cost. I look at what the listener allocates, whether it copies the sample, and whether the vector of functions reallocates when a listener subscribes on the hot path. I do not rewrite the list as CRTP unless there is one listener type and the design does not need a runtime list. Removing `std::function` to save a branch the profiler cannot see is churn. I do forbid subscribing, and therefore allocating, on the 1 ms path.

**Weak signal.** "Replace every std::function with a template to modernize the loop."

**Follow-up.** What would you measure before and after a CRTP rewrite?

## Q6. A policy class uses a static mutable counter inside `accept`. Why is that a review defect on a multi-threaded service?

**Strong answer.** The policy looks like a pure compile-time choice, but the static counter is shared mutable state. Concurrent `allow` calls are a data race. The counter also couples every `Gate<ThatPolicy>` in the process. I pass a value into `accept` or I store the counter in the `Gate` object, and I synchronize it if it is shared. Static state in a header-only policy is the same bug as a function-local `static` counter (T01), with a wider set of callers.

**Weak signal.** "Static is fine because the policy is stateless by convention."

**Follow-up.** How does this interact with tests that run in parallel?
