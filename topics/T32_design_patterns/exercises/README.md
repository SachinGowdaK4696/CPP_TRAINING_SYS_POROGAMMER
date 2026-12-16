# T32 Exercises

## 1. Trace

`make_sensor("rail")` returns a `unique_ptr<Sensor>` to a `Rail`. `make_sensor("nope")` returns an empty pointer. A `Scale*` points at a `Milli` whose `apply` divides by 1000. What is `apply(3300)`?

## 2. Fix the code

`SlotPool` has two slots. `acquire` returns the index of a free slot or `std::nullopt`. `release` marks a slot free. The third acquire fails. After releasing the first slot, the next acquire returns that same index. Do not allocate.

```cpp
int* acquire() { return new int(0); }
```

A compiling solution is `../solutions/object_pool.cpp`.

## 3. System question

A UI team asks for Observer so every new log line updates three widgets, and the same process has a 1 ms control loop. Where is Observer a good fit, and what do you refuse to put on the control loop's publish path?
