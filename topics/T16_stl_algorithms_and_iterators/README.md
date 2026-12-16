# T16 STL algorithms and iterators

## Outcome

You can name the iterator categories algorithms require, and you can sort, search, transform, and accumulate without writing the loop by hand. You can delete matching elements with erase-remove. You know what a predicate must not do, and you know why `std::execution::par` is a decision about data races and not just a speed flag.

## Why it matters on a system

Filtering a frame, summing a window, and compacting a buffer are algorithms. Hand-rolled loops get the end iterator wrong or erase while iterating. A lead also wants to hear that a parallel policy is only legal when element accesses do not race and the predicate does not throw you into undefined territory. This course does not link a parallel backend. The sequential algorithms are the ones the examples run.

## The rule

Iterator categories are a contract:

- **Input**: read once, single pass (`istream_iterator`).
- **Output**: write once, single pass.
- **Forward**: multi-pass read and write (`forward_list`, `unordered_map`).
- **Bidirectional**: also decrement (`list`, `map`).
- **Random access**: also jump in constant time (`vector`, `deque`, `array`). Contiguous is the C++17 refinement for `vector` and `array`: elements are adjacent.

`std::sort` needs random-access iterators and a strict weak ordering, the same rule as a map comparator. `std::lower_bound` needs a partitioned or sorted range and returns the first position where the value could be inserted. `std::find` is linear and does not require a sorted range. `std::transform` writes the results of a unary or binary operation. `std::accumulate` folds a range into an initial value from the left. The initial value's type is the accumulator type: `accumulate` of `vector<uint8_t>` with `0` (an `int`) accumulates in `int`. With a `uint8_t` initial value it would wrap modulo 256.

**Erase-remove** is how you drop elements from a `vector` in one compaction:

```cpp
samples.erase(std::remove(samples.begin(), samples.end(), 2), samples.end());
```

`std::remove` moves the kept elements forward and returns the new logical end. It does not change `size()`. The following `erase` destroys the tail. `remove_if` takes a predicate. The predicate must not modify the elements it is asked to compare in a way that changes the ordering other algorithms rely on, and it must be safe to copy. Algorithms may copy predicates and may visit elements in an unspecified order unless the algorithm says otherwise. `sort` is not stable. `stable_sort` is.

**Parallel policies** (`std::execution::seq`, `par`, `par_unseq`) exist in C++17. `par` may run the algorithm on multiple threads. Element access must not race. A predicate that takes a mutex can deadlock under `par_unseq`, which may interleave vectorized calls on the same thread. `seq` is the sequential policy. Using `par` requires a standard library built with a parallel backend (often TBB). These examples stay sequential so they build with a stock libstdc++.

## Pitfalls

- `remove` without `erase` leaves the tail in a moved-from but still-in-size state. The size does not shrink. Callers that trust `size()` still see the old count.
- `lower_bound` on an unsorted range is not a search. The result is meaningless and the algorithm still runs.
- Comparing iterators from different containers, or using an iterator after invalidation, is undefined. Algorithms do not extend object lifetimes.
- `accumulate` on an empty range returns the initial value. That is defined and useful.
- A predicate that throws is allowed unless the algorithm is specified `noexcept`, but it will not give you a strong guarantee unless the algorithm says so. Prefer not to throw from a comparison.

## In this folder

- `examples/sort_find_transform.cpp` sorts, `lower_bound`s, and doubles into a second vector.
- `examples/erase_remove.cpp` drops every `2` and then checks `size`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
