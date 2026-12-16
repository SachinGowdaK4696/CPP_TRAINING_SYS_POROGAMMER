# T07 Exercises

## 1. Trace

`Handle` is move-only. Its destructor releases the id. `Handle source(4); Handle dest = std::move(source);` then both objects leave scope. Which destructor releases id `4`, and what does the other destructor see?

## 2. Fix the code

`Counter::add` and `Counter::get` must update `value_` under `mutex_` using `std::lock_guard`, including the const getter. The mutex is `mutable` so a const method can lock it. Do not call `lock` and `unlock` by hand. After `add(4)` and `add(5)`, `get()` returns `9`.

```cpp
class Counter {
 public:
  void add(int delta) {
    mutex_.lock();
    value_ += delta;
    mutex_.unlock();
  }
  int get() const { return value_; }
 private:
  std::mutex mutex_;
  int value_ = 0;
};
```

`get` reads `value_` with no synchronization. Even in this single-threaded solution, take the lock so the type is safe to share later. A compiling solution is `../solutions/scoped_lock_count.cpp`.

## 3. System question

A driver function builds `std::string name = "adc0";`, passes `std::string_view{name}` into a registry that stores the view, then returns. The registry reads the view on the next sample. Who owns the characters at the moment of the read, and what type should the registry store if it must keep the name?
