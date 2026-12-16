# T10 Solutions

## 1. Trace

`T` is deduced as `std::string&`. Collapsing `std::string& &&` yields `std::string&`. The parameter is an lvalue reference. Inside the function the expression `value` is an lvalue because it is a name. `std::forward<T>(value)` casts it back to `std::string&`.

An rvalue argument such as `std::string{"temp"}` deduces `T` as `std::string`, and the parameter type is `std::string&&`.

## 2. Fix the code

See [relay.cpp](relay.cpp). `relay` forwards with `std::forward<T>`. The named string selects `sink(const std::string&)`, so `kept` is unchanged. The temporary selects `sink(std::string&&)`. `std::move` in the exercise would have selected the rvalue overload for `kept` as well.

## 3. System question

`auto` drops the reference and the const, so `sample` is a `Sample` copy. That is a snapshot of the object at the moment of the copy, but only if `Sample`'s copy constructor sees a stable object. A concurrent writer racing with that copy is a data race unless `read` synchronizes. `auto` did not add a lock.

`const auto&` would be a `const Sample&` bound to the member. It is not a snapshot. The device thread can change the member while the caller reads it, which is a data race if there is no synchronization, and a logical tear if there is a lock the caller does not hold.

A by-value return from `read`, taken while `read` holds the driver lock, is the snapshot with a defined critical section. The caller's `auto sample` then owns an independent value. Returning `const Sample&` and letting the caller copy under no lock just moves the race to the call site.
