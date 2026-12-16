# T15 Exercises

## 1. Trace

`std::map<int, std::string> speeds{{3, "fast"}, {1, "slow"}};` What is `speeds.begin()->first`? What does `speeds[2]` do to `size()` if `2` was absent and the mapped type is `std::string`?

## 2. Fix the code

Build an `unordered_map<int, std::string>`, `reserve(8)`, then insert three entries. The bucket count after the inserts must equal the bucket count after `reserve`. `at(2)` is `"b"`.

```cpp
std::unordered_map<int, std::string> names;
names.emplace(1, "a");
names.emplace(2, "b");
names.emplace(3, "c");
```

A compiling solution is `../solutions/rehash_bound.cpp`.

## 3. System question

Signal names are keys in a `std::map<std::string, Signal>`. The decode loop looks up every frame by name, and names are stable for the life of the process. What would you change for a bounded decode path, and what invariant of the comparator or hash would you be giving up or keeping?
