# T30 Exercises

## 1. Trace

A loop sums `Sample::value` and never reads `Sample::flags`. Why can a packed array of the values touch fewer cache lines than an array of `Sample`? Why is one timing run not enough to declare a winner?

## 2. Fix the code

Sum the even values from `{1, 2, 3, 4}` into a `vector` that `reserve`s the input count before the loop. The sum is 6. Do not allocate inside the per-element work beyond what `reserve` already did. `push_back` of an even value must not reallocate if the reserve was large enough.

```cpp
std::int64_t sum = 0;
for (int value : values) {
  std::vector<int> one{value};
  if ((one[0] & 1) == 0) {
    sum += one[0];
  }
}
```

A compiling solution is `../solutions/reserve_hot_path.cpp`.

## 3. System question

A CAN receive path `memcpy`s every frame into a `std::vector` so the decoder can keep it, and the profiler says the copy is hot. When is removing the copy a lifetime bug, and what bound do you keep even if you eliminate the copy?
