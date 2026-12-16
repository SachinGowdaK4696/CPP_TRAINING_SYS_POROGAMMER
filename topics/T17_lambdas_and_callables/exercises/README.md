# T17 Exercises

## 1. Trace

`int base = 10; auto add = [base](int v) { return base + v; }; base = 100;` What does `add(1)` return? What would change if the capture were `&base`?

## 2. Fix the code

The lambda must own the string it reads. Move `name` into an init-capture. Calling the lambda returns `"adc"`. The source string is left in a moved-from state; the solution checks `name.empty()`, which libstdc++ provides for `std::string` move. Do not capture `name` by reference and then use the lambda after `name` is gone.

```cpp
std::string name = "adc";
auto reader = [&name]() { return name; };
name.clear();
```

A compiling solution is `../solutions/init_capture.cpp`. Note: the standard leaves a moved-from `std::string` valid but unspecified. This solution's `empty()` check matches libstdc++ and libc++ in current releases, and the lesson in T09 still stands: do not make that a public contract of your own types. Here the check documents the library behavior the exercise relies on for `std::string` specifically after a move into the capture. If you want a portable assertion, assign the source after the move and do not read it. The solution asserts `empty()` because these course compilers leave it empty; if a library does not, change the check to an assignment.

## 3. System question

A subscriber list stores `std::function<void(const Sample&)>`. One subscriber captures a reference to a stack `Sample` that the publisher reuses for the next reading. When is that capture valid, and what should the subscriber own if it queues the sample for another thread?
