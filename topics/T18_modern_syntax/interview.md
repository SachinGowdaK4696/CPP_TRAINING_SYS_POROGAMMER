# T18 Interview

## Q1. What is the difference between `std::vector<int> a(10)` and `std::vector<int> b{10}`?

**Strong answer.** Parentheses call the count constructor: ten elements, value-initialized to 0. Braces prefer `initializer_list`: one element whose value is 10. I do not switch braces on and off as a style without looking at the constructors. For an empty vector I use `{}` or nothing. For a count I use parentheses and a name for the count so the next reader does not "fix" it to braces.

**Weak signal.** "Braces and parentheses are the same initialization."

**Follow-up.** Why does `int x{1.5}` fail when `int x = 1.5` compiles?

## Q2. What does `auto [id, value] = sample;` do for an aggregate `Sample`?

**Strong answer.** It copies `sample` and introduces names for the public members in declaration order. `auto&` would refer to the existing object. The number of names must match. This is not reflection and it does not skip private members; a type with private data is not an aggregate and will not bind unless it is tuple-like (`tuple`, `pair`, `array`). I use it to unpack a return value in a small scope, not to invent a second API.

**Weak signal.** "Structured bindings create two new ints that stay linked to the original." The `auto` form copies. The link exists for `auto&`.

**Follow-up.** Can you return one of the names by reference if the aggregate is a local?

## Q3. Why put a variable in `if (auto node = table.extract(key); !node.empty())`?

**Strong answer.** The node handle's scope is the `if` statement, including the else branch, and it does not leak into the rest of the function. That keeps an empty-handle check next to the use. The same pattern fits a lock that exists only for the branch, or a `unique_ptr` returned from a factory. I still do not hide a large body in the condition.

**Weak signal.** "It is only a shorter way to write two lines, with the same scope as a declaration above the if."

**Follow-up.** Is the variable in scope in the `else` branch?

## Q4. A function returns an error code and callers ignore it. What attribute do you add, and what does it not do?

**Strong answer.** `[[nodiscard]]` on the function. With warnings enabled, discarding the return value is diagnosed. It does not turn the mistake into a logic-proof program: a caller can cast to `void` and silence it, and the attribute does not choose between exceptions and error codes. I put it on factories and on functions whose whole point is the returned status. I do not put it on every getter by habit if half the call sites are intentional discards in tests... actually I do put it on status returns. I do not put it on `printf`-style functions where the count is often ignored, unless the project wants that discipline.

**Weak signal.** "nodiscard makes the return value mandatory in the type system, like a must-use type in another language." It is a warning attribute.

**Follow-up.** What warning flag in this course makes that visible?

## Q5. A header contains `inline constexpr int kMaxFrames = 64;` and another engineer replaces `inline` with a plain definition. What breaks when two TUs include it?

**Strong answer.** `inline constexpr` at namespace scope is one external object, safe to include from many TUs. `constexpr` implies `const`. It implies `inline` for a static data member, not for a namespace-scope variable. Dropping `inline` and leaving `constexpr int kMaxFrames = 64;` gives each TU its own object with internal linkage. The link succeeds, and any inline function that ODR-uses the address can see different addresses in different TUs. Replacing the line with a non-const `int kMaxFrames = 64;` is a multiple-definition error, because that variable has external linkage. I keep `inline constexpr` when the header must publish one object. I do not put a mutable non-inline counter in a header.

**Weak signal.** "constexpr always means internal linkage, so copies are fine."

**Follow-up.** What is the difference between that and a function-local static?

## Q6. You are reviewing `std::initializer_list<Buffer>` as the way to pass a few buffers into a logger. What do you object to?

**Strong answer.** The elements of an `initializer_list` are const, so the logger cannot move the buffers out. It copies them. The list itself refers to a temporary array that dies at the end of the full-expression, so storing the `initializer_list` stores dangling pointers. I would take a `std::vector<Buffer>` by value, or a pointer and a count, or a function template that owns an array. Brace initialization at the call site is still fine if the callee takes a real container by value.

**Weak signal.** "initializer_list is a lightweight vector and it owns the elements."

**Follow-up.** How long do the backing elements of a temporary initializer_list live?
