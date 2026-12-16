# T25 Exercises

## 1. Trace

Thread A locks `from_` then `to_`. Thread B locks `to_` then `from_`. Both have taken their first lock. What happens when each tries to take the second, and which standard lock type avoids depending on that order?

## 2. Fix the code

`transfer` moves `amount` from `from_balance_` to `to_balance_` while holding both mutexes through `std::scoped_lock`. The balances start at 10 and 0. After `transfer(4)` they are 6 and 4. The getters lock only the mutex they read. This solution is single-threaded; the lock types are still the ones you would need if it were not.

```cpp
void transfer(int amount) {
  std::lock_guard<std::mutex> first(from_);
  std::lock_guard<std::mutex> second(to_);
  from_balance_ -= amount;
  to_balance_ += amount;
}
```

Two `lock_guard`s lock in a fixed order. A second function that locks `to_` then `from_` can deadlock with this one. A compiling solution is `../solutions/scoped_transfer.cpp`.

## 3. System question

A logger thread is `detach`ed from `main`, and it captures a reference to a `std::vector` of lines owned by `main`. `main` returns. What is undefined, and what shutdown sequence do you want instead?
