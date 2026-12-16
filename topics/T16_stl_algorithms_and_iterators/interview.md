# T16 Interview

## Q1. Which iterator category does `std::sort` require, and which containers provide it?

**Strong answer.** Random-access iterators. `vector`, `deque`, `array`, and raw pointers provide them. `list` does not; it has its own `sort` member that relinks nodes. `forward_list` is forward-only. I do not pass list iterators to `std::sort` and expect it to compile. Contiguous iterators are a stronger C++17 guarantee that the elements are adjacent, which is what a C API needs. `deque` is random-access and not contiguous.

**Weak signal.** "Any iterator works with sort because the algorithm is generic."

**Follow-up.** What does `lower_bound` require of the range besides the iterator category?

## Q2. Why is erase-remove two steps?

**Strong answer.** `std::remove` cannot know how to erase, because a forward iterator cannot shrink a `vector`. It compacts kept elements to the front and returns one past the last kept element. The container's `erase` from that iterator to `end()` destroys the leftovers and updates `size()`. Skipping `erase` leaves the size unchanged. For `list`, the member `erase` / `remove` is the better tool because node erasure does not need compaction.

**Weak signal.** "std::remove erases, so the vector is shorter."

**Follow-up.** What does the tail contain after `remove` and before `erase`?

## Q3. What is the type of the sum?

```cpp
std::vector<std::uint8_t> bytes{200, 200};
auto total = std::accumulate(bytes.begin(), bytes.end(), 0);
```

**Strong answer.** The initial value `0` is an `int`, so the accumulator is `int` and `total` is `int` with value `400`. If the initial value were `std::uint8_t{0}`, the additions would happen in `uint8_t` after the usual promotions... actually the standard accumulate does `init = init + *it`, and `uint8_t + uint8_t` promotes to `int` and then assigns back to a `uint8_t` init, so it would wrap. I name the initial value's type on purpose. I do not let a byte counter overflow by accident.

**Weak signal.** "The element type decides the sum, so this is a byte."

**Follow-up.** What does accumulate return for an empty range?

## Q4. A predicate passed to `remove_if` erases from the same vector. What is wrong?

**Strong answer.** The predicate is invoked by the algorithm while it is shifting elements. Erasing inside the predicate invalidates the iterators the algorithm is using. That is undefined. Predicates should be observations: return a bool, do not mutate the container, do not depend on visit order. If I need to both decide and record a side effect, I make the side effect something that does not invalidate this range, or I split the pass.

**Weak signal.** "The algorithm passes each element once, so erasing the current one is safe."

**Follow-up.** May the algorithm copy the predicate?

## Q5. You are reviewing a request to put `std::execution::par` on a `transform` that updates a shared histogram array from every element. What do you say?

**Strong answer.** `par` allows the implementation to call the operation on different threads. Increments of the same histogram bins are data races unless the bins are atomics or the update is synchronized. `par_unseq` is stricter: the operation must not take locks in a way that assumes it is the only invocation on the thread, because vectorization can interleave them. I keep the sequential algorithm unless the histogram is private per chunk and merged afterwards. A parallel policy is not a build flag I sprinkle for speed. This course does not link TBB; turning the policy on is a separate dependency and a race review.

**Weak signal.** "par is faster and the standard library makes the lambda thread-safe."

**Follow-up.** What does `seq` guarantee that `par` does not?

## Q6. A binary search is implemented as `std::find` on a sorted `vector` of 100000 signal ids. What do you change?

**Strong answer.** `find` is linear. The range is sorted, so `lower_bound` is logarithmic and then I compare the element because `lower_bound` returns an insertion point even when the key is absent. `std::binary_search` returns only a bool. If the pattern is "always search a static table", I also consider `unordered_map` built once, or a perfect layout for dense ids. I do not sort on every lookup. Sort once, search many times, and do not interleave inserts without re-establishing the order.

**Weak signal.** "find is clear, and linear is fine until we profile." For a known sorted table of that size I still change it; the complexity is the bug, not a mystery hotspot.

**Follow-up.** What fails if a later insert does not keep the vector sorted?
