# T14 Exercises

## 1. Trace

`std::vector<int> v; v.reserve(2); v.push_back(1); int* p = v.data(); v.push_back(2);` Is `p` still valid? What if a third `push_back` happens with no further `reserve`?

## 2. Fix the code

`collect` receives a pointer and a count and returns a `vector<Reading>`. It must `reserve(count)` and `emplace_back` a `Reading` with the index and the value. It must not `push_back` a default `Reading` and then assign. For input `{5, 6, 7}` the last element has id `2` and value `7`.

```cpp
std::vector<Reading> collect(const int* values, std::size_t count) {
  std::vector<Reading> out;
  for (std::size_t i = 0; i < count; ++i) {
    Reading reading;
    reading.id = static_cast<int>(i);
    reading.value = values[i];
    out.push_back(reading);
  }
  return out;
}
```

`Reading` in the solution is an aggregate. A compiling solution is `../solutions/bounded_emplace.cpp`.

## 3. System question

A telemetry queue is `std::deque<Frame>` so the producer can `push_back` and the consumer can `pop_front` without sliding the whole buffer. The consumer also keeps `Frame* current = &queue.front()` across a `push_back` from another thread. What does the container guarantee about that pointer in a single thread, and what does it not guarantee about the other thread?
