# T24 Exercises

## 1. Trace

`append_pair` copies the vector, pushes twice, then swaps. `push_back` throws `std::bad_alloc` on the second push. What does the caller's vector contain?

## 2. Fix the code

`Samples::replace` takes the next buffer by value and swaps it in. Mark it `noexcept`. After replacing with `{1, 2, 3}`, then with an empty vector, then with `{9}`, the visible size is 1 and the only element is 9.

```cpp
class Samples {
 public:
  void replace(const std::vector<int>& next) { data_ = next; }
 private:
  std::vector<int> data_;
};
```

The draft copy-assigns. That can throw and offers the strong guarantee only if `vector` assignment does, but it is a poor `noexcept` candidate. A compiling solution is `../solutions/noexcept_swap.cpp`.

## 3. System question

A 1 ms loop calls a parser that throws `std::runtime_error` on a bad frame, and the thread function is not `noexcept`. The team also wants the loop to keep running after a bad frame. What guarantee and what API do you want on the parser, and what must the thread function not let escape?
