# T11 Smart pointers

## Outcome

You choose `unique_ptr` for a single owner, `shared_ptr` only when ownership is actually shared, and `weak_ptr` to observe a `shared_ptr` without keeping it alive. You can explain the control block, a cycle, `make_shared` / `make_unique`, and a custom deleter.

## Why it matters on a system

Owning raw pointers fail in the ways T07 and T08 described. Smart pointers encode the owner in the type, which is what you want at API boundaries. The new failure mode is using `shared_ptr` as a default: atomic reference-count traffic on the hot path, a cycle that leaks a session, and a `weak_ptr::lock` the caller forgets to check. A lead wants unique ownership unless you can name the second owner.

## The rule

`std::unique_ptr<T>` is move-only. Its destructor deletes the object with the default deleter (`delete`, or `delete[]` for `unique_ptr<T[]>`). `std::make_unique<T>(args...)` constructs `T` in one allocation (the object only) and avoids a naked `new` in your code. Do not copy a `unique_ptr`. Pass `unique_ptr<T>` by value to transfer ownership. Pass `T&` or `T*` to borrow. A function that reseats the caller's pointer takes `unique_ptr<T>&`.

`std::shared_ptr<T>` keeps a control block with a strong count and a weak count. Each copy increments the strong count. The object is destroyed when the strong count hits zero. The control block itself stays until the weak count hits zero too. Copying a `shared_ptr` is a shared-ownership operation, not a cheap pointer copy: the count update is atomic.

`std::make_shared<T>(args...)` allocates the object and the control block together. That is one allocation and better locality. The trade-off: the control block's memory, which includes the object storage, is not released until weak owners are gone. A large object kept alive only as storage because a `weak_ptr` remains is a real leak of bytes even after the destructor has run. `weak_ptr::lock()` returns an empty `shared_ptr` if the object is gone. Always test it.

```cpp
std::shared_ptr<Node> locked = child->back.lock();
if (!locked) {
  return;
}
```

A **cycle** is two `shared_ptr`s that reach each other. The strong count never hits zero. Break the cycle with `weak_ptr` on the back edge. Parent owns child; child observes parent.

A **custom deleter** is part of the `unique_ptr` type (`unique_ptr<T, Deleter>`) and is type-erased inside `shared_ptr` (the deleter lives in the control block, so `shared_ptr<T>` can close a file or return memory to a pool). Use a deleter for `fclose`, `::close`, or a C library `free` function. Do not use `shared_ptr` only to get a deleter if there is a single owner; `unique_ptr` with a deleter is the smaller tool.

`shared_ptr` to an array or to a stack object is a special case. Do not build a `shared_ptr` from the address of an automatic object with a no-op deleter unless you can explain the lifetime better than a reference would. Aliasing constructors (`shared_ptr<Member>(owner, &owner->member)`) share the owner's control block and point at a member. That is the safe way to hand out a member without a separate count.

## Pitfalls

- `unique_ptr` from `new T[n]` must be `unique_ptr<T[]>`. The wrong deleter is undefined behavior.
- Creating a `shared_ptr` from a raw pointer that another `shared_ptr` already owns makes two control blocks. Both will delete. Use the aliasing constructor or share the existing `shared_ptr`.
- `shared_from_this` requires the object to already be owned by a `shared_ptr`. Calling it from a constructor is a common crash. Prefer passing the `shared_ptr` in after construction.
- `weak_ptr::lock` is a check, not a borrow you can ignore. An expired weak pointer is not a null reference you dereference.
- Thread safety: the control block count is safe to copy across threads. The managed object is not synchronized by the pointer. Two threads using the `T` still need a mutex or a different protocol.

## In this folder

- `examples/unique_and_shared.cpp` moves a `unique_ptr` and shares a `shared_ptr` (`use_count()` is 2).
- `examples/weak_breaks_cycle.cpp` owns the child with `shared_ptr` and observes the parent with `weak_ptr`. After the parent is reset, `expired()` is true. Counts: the parent's strong count is 1 (the local only), the child's is 2 (the local and `parent->next`) before the parent is reset.
- Exercises: [exercises/README.md](exercises/README.md).

C++14 added `make_unique`. This course is C++17, so it is available. C++20 adds `make_unique_for_overwrite` and a few helpers; they are not required here.

Interview checkpoint: [interview.md](interview.md).
