# T14 Interview

## Q1. What do `size`, `capacity`, `reserve`, and `resize` mean on `vector`?

**Strong answer.** `size` is the number of constructed elements. `capacity` is how many elements the buffer can hold before reallocation. `reserve(n)` grows the buffer if needed and does not change `size` or construct elements in the new tail. `resize(n)` changes `size`, constructing or destroying elements. I `reserve` when I know an upper bound and I will `push_back`. I `resize` when the new elements should exist now.

**Weak signal.** "reserve and resize both make the vector that long, so I can index up to n."

**Follow-up.** What is undefined about `v[i]` when `i < capacity()` but `i >= size()`?

## Q2. When does `vector::push_back` invalidate pointers to existing elements?

**Strong answer.** When it reallocates, which is when `size() == capacity()` before the push (for the default allocator and the usual growth). Then every pointer, reference, and iterator is invalid. If it does not reallocate, pointers to existing elements remain valid and the past-the-end iterator does not. `reserve` before the loop is how I make a batch of pushes stay in the second case. I still do not keep an iterator across a push I have not bounded.

**Weak signal.** "push_back always invalidates everything."

**Follow-up.** What does `deque::push_back` invalidate by comparison?

## Q3. A parser holds `int* header = packet.data()` and then `packet.push_back(checksum)` with no `reserve`. What is the review comment?

**Strong answer.** If the push reallocates, `header` dangles, and the later read is undefined. I either `reserve` the final size before taking the pointer, or I take the pointer after the last mutation, or I store an index. I also ask whether this buffer belongs on a path that must not allocate. `emplace_back` does not change the invalidation rule.

**Weak signal.** "data() is stable because vector is contiguous." Contiguous is not the same as immovable.

**Follow-up.** Why is the same pattern less attractive with `deque` even when references stay valid?

## Q4. Why is `list` the wrong default for a ring of sensor samples?

**Strong answer.** Samples are scanned linearly and should sit in one cache-friendly array. `list` allocates a node per element, chases pointers, and makes `size` walks or extra bookkeeping the cost of "iterators stay valid". I want `vector` or a fixed array unless some other code holds iterators across insertions and those iterators are the actual requirement. Invalidation safety is not free.

**Weak signal.** "list is faster at insert in the middle, so it is faster."

**Follow-up.** What does `forward_list` make clumsier than `list`?

## Q5. You are reviewing a driver that `resize`s a `vector<Sample>` to the channel count in the constructor and never grows it again. What do you still check?

**Strong answer.** I check that later code cannot `push_back`, that `Sample`'s default constructor is acceptable to run for every channel, and that a later `resize` downward destroys the right elements. If `Sample` should not be default-constructed, the constructor should `reserve` and `emplace_back` real samples. I check that a reference taken to `channels[i]` is not held across any later growth. Fixed after init is a good contract only if the type enforces it.

**Weak signal.** "resize in the constructor means the vector is basically an array."

**Follow-up.** How would `std::array` change the API if the channel count is a compile-time constant?

## Q6. An erase loop deletes elements from a `vector` while incrementing the iterator. What failure do you describe, and what do you replace it with?

**Strong answer.** `erase` invalidates iterators at and after the erased element, so `++it` after `erase(it)` is already invalid, and even the `it = erase` form is required: the return value is the next element. The other bug is skipping the element now sitting at `it` if you both assign the return and increment. I replace a predicate filter with the erase-remove idiom: `erase(remove_if(...), end())`, which compacts in linear time. For a `list`, `erase` returns the next iterator and other iterators stay valid, which is a different loop.

**Weak signal.** "I will iterate by index and erase i, then i++." That skips the next element too, because the tail slid down.

**Follow-up.** What is the complexity of erasing a middle element of a `vector`?
