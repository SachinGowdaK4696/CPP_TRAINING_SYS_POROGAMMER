# T10 Interview

## Q1. When is `T&&` a forwarding reference?

**Strong answer.** When `T` is a template parameter deduced from that function argument and the parameter type is exactly `T&&` (cv-unqualified `T`). An lvalue argument deduces `T` as an lvalue reference and collapsing makes the parameter an lvalue reference. An rvalue argument leaves it as an rvalue reference. `std::string&&`, a member `T&&`, and `std::vector<T>&&` are ordinary rvalue references.

**Weak signal.** "Any double ampersand is a universal reference."

**Follow-up.** What is `T` if the argument is a non-const lvalue `std::string`?

## Q2. Why does the body of a forwarding function need `std::forward`?

**Strong answer.** The parameter has a name, so using it as an expression produces an lvalue, even when its type is an rvalue reference. Overload resolution would then pick a copy. `std::forward<T>` casts back to `T&&`, and reference collapsing restores the value category the caller used. `std::move` would cast unconditionally and steal from lvalue arguments.

**Weak signal.** "Forward and move are interchangeable inside a template."

**Follow-up.** What happens if you forward with the wrong explicit type argument?

## Q3. What are the types of these variables?

```cpp
const int value = 5;
const int& reading = value;
auto a = reading;
auto& b = reading;
decltype(auto) c = reading;
```

**Strong answer.** `a` is `int`. `auto` drops the reference and the top-level const. `b` is `const int&`. `c` is `const int&`, because `decltype` of an unparenthesized name is the declared type of that name, and `reading` was declared as a reference. `decltype(auto)` does not strip references the way `auto` does. If `reading` had been declared `const int` rather than `const int&`, `c` would be `const int`. I use `decltype(auto)` when I must preserve a return type, and I read the declaration instead of assuming it made a copy.

**Weak signal.** "auto always preserves const."

**Follow-up.** What does `auto&&` deduce for a prvalue `int`?

## Q4. A logging wrapper is declared `template <class T> void emit(T&& value)` and calls `write(value)`. Callers say temporaries are copied into the queue. Why?

**Strong answer.** `value` is an lvalue expression. `write` that takes `T` by value, or that has a `const T&` overload and a `T&&` overload, will copy. The wrapper should call `write(std::forward<T>(value))`. If `write` takes `const T&` only, there was never a move to preserve and the copy is inside `write`, which is a different review comment.

**Weak signal.** "T&& means it was already moved before emit was entered."

**Follow-up.** Should the wrapper also `std::forward` into a function that only takes `const T&`?

## Q5. You are reviewing `decltype(auto) view = parse(line);` where `parse` returns `std::string_view` into its by-value `std::string` parameter. What do you flag?

**Strong answer.** `decltype(auto)` preserves the `string_view` return, and that view refers to the parameter, which is destroyed when `parse` returns. The caller now holds a dangling view, and `decltype(auto)` made the bug easier to write because it looked like "don't change the type". If `parse` should hand ownership out, it returns `std::string`. If it should return a view, it takes `string_view` or `const string&` whose lifetime the caller controls, and the caller does not store the result past that lifetime.

**Weak signal.** "decltype(auto) extends temporaries the way auto&& does."

**Follow-up.** When does a local `auto&&` actually extend a temporary's lifetime?

## Q6. How do you decide between `auto`, `auto&`, and `decltype(auto)` in production code?

**Strong answer.** `auto` for a new value I own, knowing it drops references and top-level const. `auto&` or `const auto&` when I must refer to an existing object and I want that visible at the declaration. `decltype(auto)` only in generic forwarding code that must preserve the inner return category, with a test that an lvalue argument is not copied and an rvalue argument is not written back to. I do not use `decltype(auto)` for ordinary locals. The next reader should not need the standard to know whether the variable is a copy.

**Weak signal.** "Always decltype(auto) so nothing is sliced or copied."

**Follow-up.** What test would you add around a forwarding wrapper?
