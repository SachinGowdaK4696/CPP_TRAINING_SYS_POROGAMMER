# T15 Solutions

## 1. Trace

`map` orders keys with `std::less<int>`. `begin()` is key `1`. `operator[]` with a missing key inserts `2` mapped to an empty `std::string`, so `size()` becomes 3. That insert is easy to miss in a condition that only meant to test presence. `find` would have left the size at 2.

## 2. Fix the code

See [rehash_bound.cpp](rehash_bound.cpp). `reserve(8)` happens before any insert. The three emplaces do not change `bucket_count()`. `at(2)` returns `"b"` and does not insert.

## 3. System question

A `std::string` key allocates and the lookup is logarithmic in the number of signals, with a character compare at each step. On a bounded decode path I map the name to a dense integer id once at configuration time and look up a `std::vector<Signal>` or a plain array by that id in the frame path. The frame carries the id, not the name.

I give up ordered iteration by name on the hot path. I can keep a `map` or a sorted vector off to the side for diagnostics. If I stay with a hash table, I keep the rule that equal names hash equal and that the key bytes do not change after insertion. I do not hash on the decode path if the id already exists.
