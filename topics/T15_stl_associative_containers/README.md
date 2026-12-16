# T15 STL associative containers

## Outcome

You can choose `map` / `set` versus `unordered_map` / `unordered_set`, state the complexity, and say what a hash and a comparator must promise. You can rehash on purpose, and you can retarget a node with a node handle instead of copying the mapped value.

## Why it matters on a system

Lookup tables for signal ids, session ids, and timer handles are associative containers. The bugs are a hash that ignores a field, a comparator that does not provide a strict weak ordering, an `operator[]` that inserts a default when you only meant to look, and a rehash in the middle of a real-time loop. Leads ask average cost, worst cost, and whether the iterator in your hand survives the insert.

## The rule

`std::map` and `std::set` are ordered, typically a red-black tree. Keys are unique. `multimap` and `multiset` allow duplicates. Lookup, insert, and erase are logarithmic in the number of elements. Order is the comparator, default `std::less<Key>`, which must be a **strict weak ordering**: irreflexive, asymmetric, and transitive in the usual sense. If `comp(a, b)` and `comp(b, a)` are both false, the keys are equivalent. A comparator that returns true both ways, or that depends on a mutable field, corrupts the tree.

`std::unordered_map` and `std::unordered_set` hash keys into buckets. Average lookup is constant; the worst case is linear if every key collides. The hash and the key equality must agree: if `a == b`, then `hash(a) == hash(b)`. The hash of a key must not change while it is in the container. `reserve(n)` sets the bucket count so that `n` elements can be inserted without exceeding the max load factor, which avoids a rehash during that batch. Rehash invalidates iterators. Pointers and references to elements stay valid across rehash. They do not stay valid across erase of that element.

`operator[]` on a map default-constructs the mapped value if the key is absent. That is an insert. Use `find` or `at` when absence is not a reason to create an element. `at` throws `std::out_of_range`. `emplace` constructs in place when the key is new.

**Node handles** (C++17) let you `extract` a node, change the key, and `insert` it back without copying the mapped object. `extract` on a missing key returns an empty handle. Check it before using `key()`.

```cpp
auto node = table.extract(10);
node.key() = 11;
table.insert(std::move(node));
```

Associative containers do not invalidate iterators to other elements on insert (for `map` / `set`). For unordered containers, insert invalidates iterators if it rehashes, and not otherwise.

## Pitfalls

- Using a pointer as a key hashes the address, not the object, unless you write a hash for the pointee and you control the lifetime.
- `const` is part of map's value type: `std::pair<const Key, T>`. You cannot assign to `first`. That is why changing a key goes through `extract`.
- A floating-point key with NaN breaks ordering and equality. Do not use NaN as a key.
- `unordered_map` iteration order is not the insertion order and not the hash order you can rely on across standard libraries. If you need a stable order, use `map` or a vector you sort.
- Load factor and bucket count are observable but the exact rehash threshold is the container's. Call `reserve` rather than guessing a series of `insert`s will not rehash.

## In this folder

- `examples/map_and_set.cpp` inserts into a `map` and relies on `set` order.
- `examples/node_handle.cpp` changes a key with `extract` and `insert`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
