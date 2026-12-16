# T18 Solutions

## 1. Trace

`a(2)` is the count constructor. `a.size()` is 2 and both elements are 0. `b{2}` is an initializer list. `b.size()` is 1 and `b[0]` is 2.

## 2. Fix the code

See [no_narrowing.cpp](no_narrowing.cpp). The vector is `std::vector<int> values{1, 2, 3}`. The string is `std::string label{"adc"}`. `count` is `static_cast<int>(values.size())`. The cast is the visible narrowing. On a 64-bit platform `int count{values.size()}` is ill-formed because not every `size_t` fits in `int`.

## 3. System question

Mark the status function `[[nodiscard]]` so a warning (and this course's `-Wall` build) flags a discarded code. That catches the forgotten check. It does not decide the project's error policy. Allocation failure can still throw. A status code that is `[[nodiscard]]` does not become an exception, and a caller can silence the warning. If the status is the API, I also want an enumeration rather than a bare `int` (T01) so success and failure are not magic numbers. The attribute is the reminder. The type and the tests are the policy.
