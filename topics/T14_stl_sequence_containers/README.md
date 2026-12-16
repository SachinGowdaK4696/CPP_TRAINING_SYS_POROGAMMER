# T14 STL sequence containers

## Outcome

You can choose `array`, `vector`, `deque`, `list`, `forward_list`, or `priority_queue` from the access pattern and the invalidation rules. You can say what `reserve`, `resize`, and `emplace` do, and which iterators die when a container grows.

## Why it matters on a system

A sample buffer is almost always a sequence. The defect is a `vector` that reallocates on the real-time path, or an iterator held across `push_back`, or a `list` chosen "so nothing invalidates" and then walked on every sample at pointer-chasing cost. Leads ask what still points at the element after the mutation.

## The rule

`std::array<T, N>` is a fixed contiguous block inside the object. It does not allocate. Size is part of the type. Iterators stay valid for the object's lifetime.

`std::vector<T>` is a contiguous growable buffer. `size` is how many elements you have. `capacity` is how many it can hold before reallocation. `reserve(n)` raises capacity to at least `n` without changing size. `resize(n)` changes size, value-initializing new elements or destroying extras. `push_back` and `emplace_back` append. `emplace_back` constructs in place from constructor arguments. Prefer it when the element is not already a `T` you can move in.

Reallocation invalidates **every** iterator, pointer, and reference to elements. If `push_back` does not reallocate, only the past-the-end iterator is invalidated; pointers to existing elements remain valid. That is why `reserve` before a loop, then taking `data()`, is stable only while you stay within that capacity. Do not cache `end()`.

`std::deque<T>` is a sequence of blocks. Insertion at either end does not invalidate references to existing elements. It does invalidate iterators. It is not one contiguous array, so a pointer and a length is the wrong model, and you cannot pass `&d[0]` to a C API that expects `size()` contiguous elements unless you have checked the implementation, which you should not.

`std::list<T>` is a doubly linked list. Insert and erase invalidate only iterators to the erased elements. Splice moves nodes. Random access is linear. `std::forward_list` is the singly linked version: insertion is `insert_after`, and there is no `size()` in constant time.

`std::priority_queue` is an adapter, almost always a binary heap over a `vector`. `top` is the greatest element under the comparator, and `push` and `pop` are logarithmic. There is no efficient search for an arbitrary key and no way to walk the heap in sorted order without emptying it. Use it for "the next highest priority", not as a stand-in for `set`.

Contiguous storage (`array`, `vector`) is the default for samples you scan, hash, or DMA. `deque` fits a queue that grows at both ends and must not move existing elements in memory... actually deque may move? No, references stay valid on end insertion. `list` fits a queue of nodes you hold iterators to across insertions, and almost nothing else on a hot path.

```cpp
samples.reserve(4);
samples.push_back(10);
const int* first = samples.data();
samples.push_back(20);  // first still valid: no reallocation
```

## Pitfalls

- `reserve` is not a size. Reading `samples[i]` for `i >= size()` is undefined even if `i < capacity()`.
- `resize` value-initializes. For a type with an expensive default constructor, `reserve` plus `emplace_back` is the tool you meant.
- Erasing in a `vector` invalidates iterators at and after the erase point. The loop `for (auto it = v.begin(); it != v.end(); ++it) if (pred(*it)) v.erase(it);` skips elements and uses invalidated iterators. The fix is the erase-remove idiom in T16, or `it = v.erase(it)`.
- `vector<bool>` is a proxy specialization. References are not real `bool&`. Do not use it as a bitset stand-in without reading the specification. `std::bitset` or `vector<char>` is usually what you wanted.
- Moving a `vector` leaves the source valid and empty for the standard move constructor. Pointers into the old buffer now belong to the destination. Pointers into the source are not yours to use.

## In this folder

- `examples/vector_reserve.cpp` reserves, then appends, and checks that `data()` did not move.
- `examples/list_and_array.cpp` keeps a `list` iterator across `emplace_back`, which stays valid, and reads a `std::array`.
- `examples/priority_queue.cpp` pushes three priorities and pops them from highest to lowest.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
