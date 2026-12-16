# T28 Exercises

## 1. Trace

An SPSC ring has N = 8. How many successful `try_push` calls fit before `try_pop` if the consumer has not run, and which comparison reports full?

## 2. Fix the code

`DropQueue<int, 2>` is a mutex-guarded ring. `push` stores the value or, when two values are already stored, increments a drop counter and returns false. `pop` returns the oldest value. After `push(1)`, `push(2)`, `push(3)`, and one `pop`, the popped value is 1 and `dropped()` is 1. Do not allocate on `push`.

```cpp
std::queue<int> queue;
queue.push(1);
queue.push(2);
queue.push(3);
```

The draft is unbounded. A compiling solution is `../solutions/bounded_drop_queue.cpp`.

## 3. System question

A lock-free stack of CAN frames uses CAS on a `Frame*` and returns popped frames to a free list that another thread immediately reuses. Describe ABA in this design, and say why you would still start from the bounded mutex queue unless the topology and the reclamation scheme are written down.
