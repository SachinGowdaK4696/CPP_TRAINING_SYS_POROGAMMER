# T20 Exercises

## 1. Trace

`template <typename T> T larger(T a, T b);` is called as `larger(3, 9)` and as `larger(1, 2.0)`. Which call instantiates, and what type does it use?

## 2. Fix the code

`Ring<T, N>` stores a `std::array<T, N>` and `push` fails when `count == N`. `IntRing<N>` is an alias for `Ring<int, N>`. Push `1` and `2` into `IntRing<2>`, then show that a third push returns false. Do not allocate.

```cpp
struct Ring {
  int slots[2];
  int count = 0;
};
```

A compiling solution is `../solutions/ring_alias.cpp`.

## 3. System question

A protocol has CRC widths 8 and 16. A teammate copies `crc8` and `crc16` as two functions with the same bug in both. How would a template or a non-type parameter remove the copy, and when would a full specialization still be justified?
