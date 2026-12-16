# T17 Interview

## Q1. When does a by-copy capture observe a later write to the original variable?

**Strong answer.** It does not. The member is copied when the lambda is created. Later writes to the original change the original only. A by-reference capture observes later writes and dangles if the original dies. I choose copy when the lambda must outlive the scope and the value is small or owning. I choose reference when the lambda is used only inside the scope and I mean to see updates.

**Weak signal.** "Lambdas always see the current value of captured variables."

**Follow-up.** What does `mutable` change?

## Q2. Why can a captureless lambda be passed to a C function that takes a function pointer, while a capturing lambda cannot?

**Strong answer.** A captureless lambda has a conversion to a function pointer of the matching signature. There is no state to pass. A capturing lambda is an object with members; it does not convert to a function pointer. For a C callback I pass a captureless function and a `void*` context, or I keep the C++ callable on the C++ side of the boundary. I do not try to `reinterpret_cast` a `std::function` to a function pointer.

**Weak signal.** "All lambdas are just functions, so the address is the lambda."

**Follow-up.** Where do you put state for a C callback if you cannot capture?

## Q3. What does this init-capture own?

```cpp
auto reader = [owned = std::move(name)]() { return owned; };
```

**Strong answer.** The lambda object owns a `std::string` member initialized by moving from `name`. After the lambda is created, `name` is valid but unspecified (in practice often empty, not a contract). The string lives as long as the lambda, including if the lambda is returned by value. `return owned;` returns a copy because the call operator is const and `owned` is an lvalue member. I would `return owned;` knowingly as a copy, or mark the lambda mutable and move out only if the lambda is single-use.

**Weak signal.** "It captures name by reference and also moves it."

**Follow-up.** Can this lambda be stored in `std::function<std::string()>`?

## Q4. A hot path wraps every predicate in `std::function<bool(const Frame&)>` before calling it once. What do you change?

**Strong answer.** I keep the predicate as a template parameter or `auto` so the call inlines and does not allocate. `std::function` is for storage across a type-erased boundary: a list of subscribers, a saved completion handler. Even when small-buffer optimization avoids the heap, the call is indirect. I measure before I accept that on a per-frame path. If the callable is move-only, `std::function` does not fit in C++17 anyway.

**Weak signal.** "std::function is the standard way to pass a lambda, so it belongs on the signature."

**Follow-up.** When is the empty `std::function` a reasonable state?

## Q5. A timer stores `std::function<void()>` built from `[&session]{ session.on_tick(); }` and the timer can fire after `session` is destroyed. What is the defect, and what ownership do you want?

**Strong answer.** The capture is a reference (or a `this` pointer) to an object the timer does not keep alive. Firing after destruction is undefined. I want the timer to own a `shared_ptr` to the session via init-capture, or to hold a `weak_ptr` and `lock()` inside the callback, or to be cancelled and joined before `session` dies. The join-before-destroy approach is the one I prefer when the session is the unique owner of the timer. `shared_ptr` in the callback is how cycles start if the session also owns the timer. Then `weak_ptr` is the back edge.

**Weak signal.** "A lambda keeps every captured object alive."

**Follow-up.** How does `[*this]` differ from `[this]`?

## Q6. `std::bind(&Handler::on, handler, _1)` is passed to a thread pool. What do you need to know about `handler`?

**Strong answer.** I need to know whether `bind` copied `handler` or stored a pointer or reference. The default decays and copies. A copy that does not share state with the caller's handler is a logic bug if both must see the same counters. A `std::ref` that outlives the pool is a dangling reference. I replace this with a lambda that captures an explicit `shared_ptr` or an explicit copy, so the ownership is visible. I also check that `on` is safe to run on a pool thread.

**Weak signal.** "bind is just a lambda. The object is referenced."

**Follow-up.** What does `std::invoke` add for pointer-to-member calls?
