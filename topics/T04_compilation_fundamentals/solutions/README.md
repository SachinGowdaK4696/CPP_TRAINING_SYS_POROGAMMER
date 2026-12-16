# T04 Solutions

## 1. Trace

`adjust` is a non-inline function with external linkage, defined in every TU that includes the header. The include guard does not merge those definitions. The linker reports a multiple definition of `adjust`. It never gets as far as a clean run of `adjust(3)`. If the function were `inline` and both copies matched, the call would return `4`.

## 2. Fix the code

See [clamp.hpp](clamp.hpp) and [inline_header_user.cpp](inline_header_user.cpp). The function is `inline`, so identical definitions may appear in more than one TU. The include guard still matters so one TU does not define the function twice. `clamp_to_nonnegative(-4)` is `0`. `clamp_to_nonnegative(4)` is `4`.

## 3. System question

Defining `int g_verbose` in the header gives every TU a definition. That is an ODR / multiple-definition error. Declare `extern int g_verbose;` in the header and define it in one `.cpp`, or use `inline int g_verbose = 0;` in C++17 if you accept a mutable inline variable.

The macro evaluates nothing about types, depends on `printf` having been declared, and can clash with any other `LOG`. It also encourages logging a pointer with no lifetime story. Prefer a real function. If the flag is fixed before threads start and only read afterwards, publish it once (for example store a `std::atomic<int>` or document a happens-before by starting threads after the write). A plain `int` read from many threads while another thread writes it is a data race. "Set before threads start" is a real design only if nothing writes it later.
