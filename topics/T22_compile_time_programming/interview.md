# T22 Interview

## Q1. What does `constexpr` on a function promise, and what does it not promise?

**Strong answer.** It promises the function can be used in a constant expression when the arguments are constant and the evaluation stays within the constexpr subset. It does not promise every call is compile-time. A runtime argument produces a runtime call. It does not by itself check a business rule; `static_assert` on a call does. C++20 `consteval` is the stronger "must be compile-time" marker. I mark small pure functions constexpr so tests and array sizes can use them.

**Weak signal.** "constexpr means the function runs at compile time and disappears from the binary."

**Follow-up.** Can a constexpr function allocate in C++17?

## Q2. Why is `static_assert(sizeof(Frame) == 8, "wire size")` better than an `if` in `main`?

**Strong answer.** The program does not build when the layout drifts. There is no path where a release image logs the error and keeps running with the wrong size. The check has no runtime cost and it sits next to the type. An `if` in `main` depends on that binary being executed, on that branch being tested, and on someone reading the log. I still want a runtime check for values that are not constant, such as a file header read from disk.

**Weak signal.** "static_assert is an assert that is compiled out of release builds." That is `assert`.

**Follow-up.** When does a static_assert inside a template fire even if you never use the template?

## Q3. What does `if constexpr` discard, compared with a runtime `if` and compared with `#if`?

**Strong answer.** When the condition depends on a template parameter and is false, the discarded branch is not instantiated, so it may name members the current type does not have. A runtime `if` type-checks both branches. `#if` removes tokens before the compiler runs, so the discarded arm can be nonsense and it is sensitive to include order and macro state. I use `if constexpr` for type-dependent code, `#if` only for real platform or feature macros, and a runtime `if` for values.

**Weak signal.** "if constexpr is a faster if."

**Follow-up.** Why is the condition required to be a constant expression?

## Q4. A scale table is `constexpr int kScale[4]`. A frame carries the index. Where do you bounds-check?

**Strong answer.** The table itself can be indexed in a `static_assert` for the entries I own. The frame index is runtime data, so the check is runtime: if the index is out of range, count a fault and do not index. A constexpr function that indexes with a caller-supplied runtime int cannot see the future index. I do not treat "it is constexpr so it is safe" as a bounds story. I may also `static_assert` the table length against the protocol's field width.

**Weak signal.** "constexpr tables cannot be indexed out of range."

**Follow-up.** What is the difference between this and a `std::array` with `at()`?

## Q5. Tag dispatch uses `Checked{}` and `Saturating{}` instead of an enum. Why would you keep that, and when would you switch to an enum?

**Strong answer.** I keep tags when the choice is a compile-time property of the call site or of a template parameter. A missing tag is a compile error if there is no catch-all. The generated code can inline the chosen function and drop the other. I switch to an enum when the choice arrives in a message or a configuration file at runtime. Then a `switch` with no default, or with a default that faults, handles a value the program did not anticipate. I do not decode a byte from the bus into a tag type with a cast and pretend it was dispatch.

**Weak signal.** "Tags are just enums with extra syntax."

**Follow-up.** What goes wrong if you add a catch-all template overload for tags?

## Q6. You are reviewing a header full of `#if defined(BOARD_A)` branches that each declare a different `kMaxChannels`, and one board fails to declare it. What do you replace?

**Strong answer.** One `constexpr int kMaxChannels` per board header that is selected by the build, plus `static_assert(kMaxChannels > 0 && kMaxChannels <= 16)` in the common header that uses it. The common code is type-checked once. A missing constant fails the compile for that board instead of falling through to a stale macro. I do not keep a default `#else` that sets the count to 1 "so it builds on the desktop" unless that default is an explicit host configuration with its own assert. Silent defaults are how the wrong board ships.

**Weak signal.** "More #ifdefs will cover the missing board."

**Follow-up.** How do you test the assert without compiling every board in one TU?
