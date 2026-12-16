# T24 Solutions

## 1. Trace

The throw happens while mutating `updated`, the local copy. Unwinding destroys that copy. `values.swap` has not run. The caller's vector is unchanged. That is the strong guarantee, paid for with a copy. `examples/strong_guarantee.cpp` is the success path.

## 2. Fix the code

See [noexcept_swap.cpp](noexcept_swap.cpp). `replace` takes `std::vector<int>` by value and swaps. `vector::swap` is `noexcept`, so the function can be `noexcept`. The by-value parameter is built in the caller; if that construction throws, `replace` is not entered and the object is unchanged. The sequence of replaces ends with a one-element vector holding 9.

## 3. System question

The parser should return `std::error_code` (or a `bool` plus an output) and leave its outputs unchanged on failure. The loop counts the bad frame and continues. That is a non-throwing failure on the hot path, not an exception used as a branch.

If the parser still throws, the thread function must catch it. An exception that leaves the thread function calls `std::terminate`. A `noexcept` thread function does the same. Catching at the top of the thread and continuing is the basic "process stays up" guarantee; it is not a substitute for a parser that reports a bad frame as a value, because a throw is the wrong tool for expected input errors on a 1 ms loop.
