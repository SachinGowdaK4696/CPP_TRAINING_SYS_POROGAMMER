# T07 Interview

## Q1. What does RAII require of the destructor if construction succeeded?

**Strong answer.** The destructor releases the resource the constructor acquired, and it does so on every exit from the scope, including return and exception unwinding. If construction throws after a partial acquire, already-constructed members are destroyed in reverse order and the constructor's own body must release anything not yet owned by a member. A fully constructed object does not ask the caller to remember `close`.

**Weak signal.** "RAII means using smart pointers."

**Follow-up.** What should a moved-from guard's destructor do?

## Q2. How do you tell an owning signature from a borrowed one?

**Strong answer.** Ownership is in the type when we can put it there: `unique_ptr` by value, a move-only handle, a container. A borrow is a reference, a pointer with a documented lifetime, or a view type. I do not encode ownership only in a comment if the type system can say it. I do not take `unique_ptr<T>&` unless I am reseating the caller's owner. I do not take `unique_ptr<T>` by value if I am only looking at the object.

**Weak signal.** "A raw pointer always means borrow and a reference always means owner." A reference is a borrow. A raw pointer is ambiguous until the API says so, which is why owning raw pointers are a review defect.

**Follow-up.** Why is `void write(std::unique_ptr<Buffer> buf)` a different contract from `void write(const Buffer& buf)`?

## Q3. What is wrong with returning this view?

```cpp
std::string_view label() {
  std::string temporary = "rail";
  return temporary;
}
```

**Strong answer.** `temporary` is destroyed at the end of `label`. The returned `string_view` borrows its characters and does not own them, so the view dangles. RAII freed the owner, which is correct, and the caller kept a borrow, which is not. Return `std::string` by value if the caller should own the text, or take a `string_view` in and return a sub-view only when the caller owns the underlying characters.

**Weak signal.** "string_view extends the temporary's life because it is like a const reference."

**Follow-up.** When does binding a temporary to a `const string&` local actually extend lifetime?

## Q4. A function locks a mutex, updates two fields, and unlocks. An early `return` was added between the updates. What is the review comment?

**Strong answer.** The early return skips `unlock` and every later lock on that mutex waits forever. I want `std::lock_guard` or `std::unique_lock` so both the return and a throw unlock. If the two updates must be atomic with respect to other threads, they stay inside one critical section. If the author unlocked early to avoid holding the lock during I/O, that is a different design: do the I/O outside, then lock only to publish the result.

**Weak signal.** "I'll add another unlock before the return." That fixes one path and misses the next one.

**Follow-up.** Why might you choose `unique_lock` over `lock_guard`?

## Q5. You are reviewing a `Socket` that closes a file descriptor in the destructor and is copyable. What do you require before this can be used on a service that accepts connections?

**Strong answer.** A copy must not mean two objects `close` the same descriptor. I delete the copy operations and implement move so the source descriptor becomes `-1` and only the owner closes. If the design truly needs shared lifetime, the owner is one object and everyone else holds a reference, or a `shared_ptr` to a socket object with a custom deleter, and I can explain who closes last. I also want close-on-exec considered for anything that forks, and I want the destructor to tolerate the empty descriptor.

**Weak signal.** "Copy the int. Both destructors can close; the second close fails harmlessly." The second `close` can close a descriptor the process has reused. That is not harmless.

**Follow-up.** What sentinel do you use after a move?

## Q6. Where is RAII the wrong shape for a hardware resource?

**Strong answer.** When release is not tied to scope. A GPIO that must stay configured for the life of the process should be owned by a process-lifetime object, not by a temporary in a helper that returns. A DMA buffer that the device still owns cannot be freed in the destructor until the device acknowledges completion; the destructor would have to wait or the type is not yet the owner. RAII is the right end state. Pretending you own a buffer the hardware is writing is how you get use-after-free on the device side. I look for a scope that matches the real owner.

**Weak signal.** "Every resource must be freed at the end of the function that acquired it."

**Follow-up.** How do you express a borrow of mapped registers that outlive the function but not the driver?
