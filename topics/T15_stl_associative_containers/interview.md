# T15 Interview

## Q1. When do you choose `map` over `unordered_map`?

**Strong answer.** I choose `map` when I need order, a range query (`lower_bound` to the next key), or a worst case that is logarithmic rather than a long collision chain. I choose `unordered_map` when the key is a good hash, I need average constant lookup, and I do not need order. I `reserve` an unordered container when the size is known so the hot path does not rehash. I do not pick the hash table only because big-O says constant if the key is large and the hash is the whole cost.

**Weak signal.** "unordered_map is always faster."

**Follow-up.** What does the hash owe the equality predicate?

## Q2. What is a strict weak ordering, and what bug does a bad comparator cause?

**Strong answer.** For a comparator `comp`, `comp(a, a)` is false, and the relation "neither comp(a, b) nor comp(b, a)" is an equivalence relation. `std::less` on integers does this. A comparator that says both `a < b` and `b < a`, or that changes as fields mutate, does not. The tree's search and insert then have undefined behavior: lost elements, infinite loops, or a crash. I test the comparator on equal keys and on a triple.

**Weak signal.** "The comparator returns true if the first argument should come first, and the container checks consistency."

**Follow-up.** Why is `<=` the wrong body for a comparator?

## Q3. What does `table[id] = "adc"` do when `id` is not present, compared with `find`?

**Strong answer.** `operator[]` default-constructs the mapped type and inserts it, then assigns. That requires the mapped type to be default-constructible, and it creates an element the caller may not have wanted. `find` returns `end()` and inserts nothing. `insert` / `try_emplace` (C++17) inserts only if the key is absent and can construct the mapped value from arguments without a default object. I use `operator[]` only when "create if missing" is the contract.

**Weak signal.** "operator[] is lookup. It throws if the key is missing." That is `at`.

**Follow-up.** Why can you not assign to `it->first` on a map iterator?

## Q4. You `extract` a node, change the key, and insert it into another map. What was avoided?

**Strong answer.** The mapped object was not copied or moved into a new node. The node itself was transferred. That matters when the mapped type is a socket, a buffer, or anything expensive or move-only... move-only mapped types can live in a map, and extract is still the way to change the key because the key is const. If `extract` returns an empty handle I do not touch `key()`. Inserting into a map that already has the new key fails and I still own the handle.

**Weak signal.** "extract deletes the element. I have to copy it back."

**Follow-up.** What happens to iterators pointing at the extracted element?

## Q5. A real-time lookup table is an `unordered_map` that grows as devices join. What do you require before this sits on the 1 ms path?

**Strong answer.** A bound. `reserve` the maximum number of devices at startup, reject joins that would exceed it, and do not insert on the 1 ms path. Lookup of an existing key does not allocate if it does not rehash, but I still do not want the hash of an unbounded string in the deadline if a dense id would do. I want a test that the bucket count is unchanged after filling to the reserved size. If the set of keys is small and dense, a `vector` indexed by id is the better table.

**Weak signal.** "Average O(1) means it is safe for a deadline."

**Follow-up.** Which pointers survive a rehash, and which iterators do not?

## Q6. Someone hashes a `const char*` session name with `std::hash<const char*>`. What is the defect?

**Strong answer.** That hash is the pointer value, not the characters, unless the library specializes it, and the standard specialization for `const char*` is not required to hash the string. Two equal C strings at different addresses are different keys. I hash `std::string` or `std::string_view` contents with a hash that reads the bytes, and I keep the key storage alive for the life of the element. The equality predicate has to compare characters too, or equal names will not find each other even if the hash collided correctly.

**Weak signal.** "Pointers hash in constant time, so it is the right key."

**Follow-up.** What fails if the string is mutated after insert?
