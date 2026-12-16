# T11 Interview

## Q1. When do you pick `unique_ptr` over `shared_ptr`?

**Strong answer.** When there is one owner. `unique_ptr` is move-only, has no control block, and makes the transfer visible at the call. `shared_ptr` is for a lifetime that genuinely has multiple owners, or for a type-erased deleter shared across an ABI boundary where `unique_ptr<T, Deleter>` would infect the type. I do not use `shared_ptr` because I have not decided who owns the object.

**Weak signal.** "shared_ptr is safer, so it is the default."

**Follow-up.** What does passing `unique_ptr` by value mean, compared with passing `T&`?

## Q2. What do the strong and weak counts mean?

**Strong answer.** The strong count is the number of `shared_ptr` owners. The managed object is destroyed when it reaches zero. The weak count tracks `weak_ptr`s plus the strong owners' claim on the control block. The control block is freed when both are done, so a remaining `weak_ptr` can still `lock` and discover that the object is gone. `weak_ptr` does not keep the object alive.

**Weak signal.** "weak_ptr is a nullable shared_ptr that still owns."

**Follow-up.** Why can `make_shared` keep a large object's memory around after the destructor has run?

## Q3. Two nodes each store `shared_ptr` to the other. What leaks, and what is the fix?

**Strong answer.** A cycle. Each strong count stays at least 1, so neither destructor runs and the whole subgraph leaks. I pick an owning direction: parent holds `shared_ptr` to child, child holds `weak_ptr` to parent. On use, the child `lock()`s the weak pointer and handles an empty result. I do not break the cycle by `reset` in the destructor if the destructor is never called.

**Weak signal.** "The leak detector will free cycles." The C++ abstract machine does not have a cycle collector.

**Follow-up.** How do you confirm the fix without a leak sanitizer?

## Q4. What is wrong with this pair?

```cpp
int* raw = new int(1);
std::shared_ptr<int> a(raw);
std::shared_ptr<int> b(raw);
```

**Strong answer.** Two control blocks both believe they own `raw`. The second destructor is a double free. Sharing must copy the `shared_ptr` (`auto b = a`) so both use one control block. If I need a `shared_ptr` to a member of an already shared object, I use the aliasing constructor. I almost never touch `new` once `make_shared` or `make_unique` can say it.

**Weak signal.** "They share because they hold the same address."

**Follow-up.** Where does the deleter live for `shared_ptr` versus `unique_ptr`?

## Q5. A socket type is `unique_ptr<FILE, int(*)(FILE*)>` with `fclose` as the deleter, and a reviewer wants it changed to `shared_ptr<FILE>` "so the type is simpler". What do you decide?

**Strong answer.** I keep `unique_ptr` if the socket has one owner. The deleter is part of the type, which is honest, and there is no atomic count on the I/O path. `shared_ptr<FILE>` with a custom deleter is justified when several components truly share the lifetime and the last one must `fclose`, or when the type must be `shared_ptr<FILE>` across an ABI that cannot mention the deleter. Simpler spelling is not a reason to share. I also want the empty state to be a null pointer, and I do not `fclose` a null `FILE*`.

**Weak signal.** "shared_ptr is simpler and fclose in the deleter is the same thing."

**Follow-up.** Can two `unique_ptr` specializations with different deleters be stored in the same container without type erasure?

## Q6. `shared_ptr<Session>` is copied into three worker threads that all call `session->on_frame()`. The author says the smart pointer made it thread-safe. What is still missing?

**Strong answer.** Copying the `shared_ptr` is thread-safe with respect to the control block: the count will not tear, and the object will not be destroyed while a thread still owns a copy. The `Session` object itself is not protected. Concurrent `on_frame` calls are a data race if they touch the same members without a mutex or without a protocol that makes those calls exclusive. I want the synchronization on `Session`, or a design where each frame is queued to one thread. The pointer choice and the data race are different reviews.

**Weak signal.** "shared_ptr uses atomics, so the object is safe."

**Follow-up.** What does `weak_ptr::lock` synchronize, and what does it not?
