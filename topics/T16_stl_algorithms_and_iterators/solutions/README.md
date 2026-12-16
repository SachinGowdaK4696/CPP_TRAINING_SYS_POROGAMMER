# T16 Solutions

## 1. Trace

`remove` does not change the container's size. `v.size()` is still 4. The returned iterator is one past the kept elements, which are `1` and `3` in some valid compaction (the relative order of kept elements is preserved by `remove`). The tail still occupies size but its values are unspecified moved-from leftovers. `erase` from that iterator to `v.end()` is what drops the size to 2. `examples/erase_remove.cpp` does both steps.

## 2. Fix the code

See [accumulate_prefix.cpp](accumulate_prefix.cpp). `std::accumulate(..., 0)` uses `int` as the accumulator. The sum of `1+2+3+4` is `10`. An empty range would return `0`, the initial value.

## 3. System question

The sort belongs in a checker or in a debug build that validates the producer's contract, not on the frame path. If the producer is ordered, the real-time path trusts that and searches with `lower_bound` only if the data is a sorted table built once. Re-sorting every frame is O(n log n) spent to recreate an invariant someone else should hold.

If order is violated, the frame path should count a fault and reject or flag the frame, not quietly repair it with `sort`. Repair hides a producer bug and spends unbounded work relative to a compare-and-reject. A single linear check that each timestamp is `>=` the previous one is enough to detect the fault.
