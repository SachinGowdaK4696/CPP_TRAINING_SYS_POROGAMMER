# T46 Exercises

## 1. Trace

A parent maps a page `MAP_SHARED`, stores `value = 0` and `ready = 0`, then `fork`s. The child sets `value = 42` and then release-stores `ready = 1`. The parent acquire-loads `ready` and only then reads `value`. What value must it see, and which edge makes that required rather than lucky?

## 2. Fix the code

`consume` reads `value` even when `ready` is still 0. It must return -1 until an acquire load sees 1, and only then return `value`.

```cpp
int consume(const std::atomic<int>& ready, int value) {
  (void)ready;
  return value;
}
```

A compiling solution is `../solutions/wait_for_publish.cpp`.

## 3. System question

Two processes share a ring. The producer locks a robust mutex, writes a slot, and is killed before it publishes the write index. The consumer's next lock returns `EOWNERDEAD`. What is unsafe to do next, and what field would have made the torn slot obvious?
