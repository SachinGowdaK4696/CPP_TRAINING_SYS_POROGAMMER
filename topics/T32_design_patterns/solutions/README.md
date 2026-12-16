# T32 Solutions

## 1. Trace

`apply(3300)` on `Milli` returns 3. The factory's empty result is how an unknown name fails without a dummy sensor. `Identity` would have returned 3300. The adapter in the example then turns a volt value into the legacy whole-number struct. `examples/factory_strategy_adapter.cpp` checks that path.

## 2. Fix the code

See [object_pool.cpp](object_pool.cpp). Two `bool` flags live inside the pool. `acquire` returns an index, not a heap pointer. The third call returns `nullopt`. `release` clears the flag, and the next `acquire` reuses that index. There is no destructor to forget because the slot is not an allocation.

## 3. System question

Observer fits the UI: widgets subscribe on a thread that is allowed to allocate and to take locks, and a missed refresh is not a control fault. The publish path can copy the line and notify outside any driver lock.

I refuse to put `std::function` subscriber lists, widget updates, or unbounded callbacks on the 1 ms loop. That loop publishes a sample into a bounded queue or a double buffer. A slower thread observes that snapshot. If the queue is full, the control loop increments a drop counter and continues. The UI is a consumer. It is not a virtual call in the controller.
