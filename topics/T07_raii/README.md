# T07 RAII

## Outcome

You tie a resource's release to an object's destructor. You can point at a signature and say whether it owns the resource or only borrows it. You do not call `unlock`, `close`, or `delete` on the success path by hand when a guard can do it, including when a function returns early or throws.

## Why it matters on a system

The resources in this course are memory, locks, file descriptors, sockets, and mapped registers. The defect pattern is the same: acquire, then a branch returns, and the release never runs. On a device that also means a GPIO left in the wrong state or a mutex left locked so every later waiter stalls. RAII makes the scope the contract. A lead separates that from "smart pointers everywhere". Sometimes the right type is a one-purpose `Port` or `Lock`, not `shared_ptr`.

## The rule

Acquisition is initialization. Release is destruction. Copy is deleted unless you have a clear meaning for two owners. Move leaves the source in an empty state that the destructor may run on safely.

```cpp
class Lock {
 public:
  explicit Lock(std::mutex& mutex) : mutex_(mutex) { mutex_.lock(); }
  Lock(const Lock&) = delete;
  ~Lock() { mutex_.unlock(); }
 private:
  std::mutex& mutex_;
};
```

The standard already ships this shape: `std::lock_guard`, `std::unique_lock`, `std::unique_ptr`, `std::fstream`. Prefer those to a hand-rolled guard unless the resource is domain-specific (a device handle, a critical section with a custom policy).

**Owning** means the object is responsible for release. The signature shows it: `std::unique_ptr<T>` by value, a `Handle` by value, a container. **Borrowed** means someone else owns it and this code only uses it for a bounded time: `T&`, `T*`, `std::string_view`, a pointer and a length. A borrow must not be stored past the owner's lifetime. `string_view` does not extend the life of a temporary string. `string_view first_word(std::string_view line)` is safe when `line` already refers to stable characters, and unsafe when the caller passes a temporary `std::string` and stores the result.

A destructor that releases must be able to run on the empty state. Moved-from handles use a sentinel (`-1` for a POSIX descriptor is the usual one) so the destructor does not close a live descriptor twice. Never throw from a destructor that is in the business of releasing during stack unwinding. Close failures in destructors are a design problem: if you must report them, close explicitly before destruction and treat the destructor as a best-effort release.

## Pitfalls

- A guard that locks in the constructor and is returned by copy will unlock in the temporary's destructor unless the type is move-only and the lock stays owned. `std::lock_guard` is not movable. `std::unique_lock` is.
- Returning a reference or view into a local buffer is not RAII. The owner died. The view is a borrow with nothing left to borrow.
- `std::shared_ptr` as a default owner shares the resource and allocates a control block. Use it when the lifetime is genuinely shared, not because you are unsure who owns it (T11).
- A mutex member plus a public `lock()` / `unlock()` pair invites an early return to skip `unlock`. Keep the lock inside `lock_guard` in the function that needs it.
- Destroying a `Handle` does not synchronize with another thread still using the raw id you previously copied out. Ownership of the id and publication of that id are different problems.

## In this folder

- `examples/owning_handle.cpp` is a move-only handle plus a tiny lock guard. The moved-from handle does not look owned.
- `examples/borrowed_view.cpp` returns a `string_view` into a caller-owned character array. The array outlives the view.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
