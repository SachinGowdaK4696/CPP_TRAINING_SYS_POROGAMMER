# T13 Exercises

## 1. Trace

A pool has 4 slots. `acquire` is called 4 times, then once more. What should the fifth call return if the pool does not grow, and what user-visible counter would you increment?

## 2. Fix the code

`BoundedLog` stores at most 4 `int` values in an array. `push` returns false and increments a drop counter when it is full. It does not allocate. After pushing `0, 1, 2, 3, 4, 5`, the size is 4, the drop count is 2, and the last stored value is 3.

```cpp
class BoundedLog {
 public:
  void push(int value) { entries_.push_back(value); }
 private:
  std::vector<int> entries_;
};
```

A compiling solution is `../solutions/bounded_log.cpp`.

## 3. System question

A frame parser allocates a `std::pmr::vector<std::uint8_t>` from a monotonic buffer, then stores that vector in a session object that lives for the whole connection while the arena is reset at the end of each frame. What breaks, and how do you split short-lived parse memory from data the session must keep?
