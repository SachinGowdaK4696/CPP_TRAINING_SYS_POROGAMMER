# T11 Solutions

## 1. Trace

`parent.use_count()` is 1. The local `parent` is the only `shared_ptr`. `child->back` is weak and does not add a strong owner.

`child.use_count()` is 2. The local `child` and `parent->next` each own it.

`examples/weak_breaks_cycle.cpp` checks these counts, then drops the parent and expects the child's back edge to expire.

## 2. Fix the code

See [custom_deleter.cpp](custom_deleter.cpp). The type is `std::unique_ptr<Port, void (*)(Port*)>` constructed with `new Port{4}` and `&close_port`. `reset()` runs the deleter, which is the single release path. `make_unique` cannot take this deleter, so the `new` is visible and paired with the `unique_ptr` in the same expression. There is no naked owning pointer left in `main`.

## 3. System question

Three threads using the connection can share one `shared_ptr<Connection>` if they truly outlive different parts of the session and any one of them may be the last user. That is real shared ownership, and the connection's members still need synchronization.

The listener must not own the connection if the connection owns the listener. That cycle leaks both. The connection owns the `Listener` with `shared_ptr` or, better, with a `unique_ptr` if it is the only owner. The listener stores `weak_ptr<Connection>` and `lock()`s it when a callback fires. If the lock fails, the connection is gone and the callback returns. I would not keep three strong pointers plus a cycle and call it an event bus.
