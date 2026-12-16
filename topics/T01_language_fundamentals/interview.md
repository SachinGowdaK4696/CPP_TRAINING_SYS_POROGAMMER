# T01 Interview

A lead uses this topic as a trace, not as trivia. They want to hear storage duration and truncation named correctly.

## Q1. What are the storage durations you rely on in ordinary C++?

**Strong answer.** Automatic storage lasts for the block. Static storage lasts for the program: namespace-scope objects, and function-local `static` objects, which are initialized once. Thread storage (`thread_local`) is per thread and is covered with concurrency. Dynamic storage is what `new` and the allocators manage. I do not call a function-local `static` "stack memory".

**Weak signal.** "Globals are bad, so I use static inside the function" with no mention that there is still one object for every caller.

**Follow-up.** Is the initialization of a function-local `static` thread-safe, and are later increments?

## Q2. Why prefer `enum class` at an API boundary?

**Strong answer.** There is no implicit conversion to an integer, so a status cannot be passed where a count is expected. The enumerators are scoped. A `switch` that names every enumerator breaks the build when a new one is added and a caller forgets a case, which is the review I want.

**Weak signal.** "It is the modern enum" with no conversion or exhaustiveness consequence.

**Follow-up.** What do you return if someone `static_cast`s an out-of-range integer into the enum?

## Q3. What does this print, and what storage is involved?

```cpp
int next() {
  static int n = 0;
  return ++n;
}
```

called twice from `main`.

**Strong answer.** `1` then `2`. `n` has static storage duration, is initialized once, and survives the return. A second call in the same process continues from the stored value. The increments are not synchronized if two threads call `next`.

**Weak signal.** "It prints 1 and 1 because the variable is inside the function."

**Follow-up.** How would you give each client its own counter without a container of ids?

## Q4. A calibration averages two `int` millivolt readings with `(a + b) / 2` and reports a value that is one millivolt low whenever the sum is odd. What happened?

**Strong answer.** Both operands are `int`, so `/` is integer division and truncates toward zero. The remainder is discarded. That is defined behavior, and it is the wrong domain rule. I would divide in a wider type or use an explicit rounding policy, and I would also check that `a + b` cannot overflow `int` before I trust the sum.

**Weak signal.** "Integer division is undefined" or "floating point will just fix it" with no overflow mention.

**Follow-up.** Where else in a sensor path is truncation easy to miss?

## Q5. You are reviewing a helper that caches the last error string in a function-local `static std::string`. What do you write on the review?

**Strong answer.** One string is shared by every caller and every thread. Concurrent calls are a data race. Even on one thread, a later call overwrites the message a caller still wants to log. The error should be a return value or an output parameter owned by the caller. A process-lifetime cache needs a mutex and a comment that explains why sharing is intentional.

**Weak signal.** "Static is faster because it is not allocated every call."

**Follow-up.** How does this change if the function is called from an ISR-shaped context that cannot take a lock?

## Q6. A module uses a namespace-scope `int g_mode` that several translation units read. What do you want to know before you accept it?

**Strong answer.** Who writes it, whether the write is synchronized, and whether initialization order across TUs matters. A mutable namespace-scope variable is process-wide shared state. If it is configuration fixed before threads start, say that in a comment and prefer `const`. If it changes at runtime, it is a concurrency design, not a convenience global. I would rather pass the mode into the functions that need it.

**Weak signal.** "Globals are always wrong, rewrite it" with no question about lifetime or publication.

**Follow-up.** What is the difference between internal linkage (`namespace { }` or `static`) and an `extern` declaration?
