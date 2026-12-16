# T01 Exercises

Try these before reading `../solutions/`.

## 1. Trace

What does each call return, and which objects have static storage duration?

```cpp
int calls = 0;

int touch(int x) {
  static int seen = 0;
  ++calls;
  ++seen;
  return seen + x;
}
```

`touch(10)` then `touch(10)` in the same run.

## 2. Fix the code

This is not a build target. The average truncates, the array is walked one past the end, and `id` was meant to be per process, not reset every call. Write a program that computes the integer mean of `3` and `8` as truncation toward zero only after you have decided that is the policy (document it), sums exactly three readings `{2, 4, 6}`, and returns increasing ids `1` then `2` from a function-local static. Put the corrected program in your own file, then compare with `../solutions/classify_storage.cpp`.

```cpp
int next_id() {
  int id = 0;
  return ++id;
}

int average_of_two(int a, int b) {
  return (a + b) / 2.0;  // still returns int; the .0 does not widen both operands first
}

int main() {
  int readings[3] = {2, 4, 6};
  int total = 0;
  for (int i = 0; i <= 3; ++i) {
    total += readings[i];
  }
  return total;
}
```

The comparison `i <= 3` reads `readings[3]`. That is undefined behavior. Do not compile or run the loop as written.

## 3. System question

A diagnostics task increments a function-local `static` "messages dropped" counter from two worker threads. The author says the C++11 magic static makes it safe. What is safe, what is still a data race, and what would you change if this counter must be correct under concurrency without taking a lock on every log line?
