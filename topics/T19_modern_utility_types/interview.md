# T19 Interview

## Q1. When is `optional<T>` a better return than a null pointer or a sentinel `-1`?

**Strong answer.** When the function returns a value it owns and absence is a normal outcome. The type forces the caller to confront emptiness, and there is no sentinel colliding with a real value. I still check before `operator*`. I do not use `optional` for a borrow; a pointer or a reference does that. I do not use `optional` when absence is a programming error that should be a contract failure rather than a value. `value()` throws; on an exception-free path I use `if (const auto& v = opt)` or `value_or`.

**Weak signal.** "optional is a nullable pointer with better syntax."

**Follow-up.** What is undefined about `*empty_optional`?

## Q2. When do you refuse `std::any` in favor of `std::variant`?

**Strong answer.** When the set of types is closed and known at compile time. `variant` makes a missed alternative a compile error in `visit`, stores the value in place, and does not require RTTI beyond what the implementation already uses for the discriminator. `any` defers the check to `any_cast` and can allocate. I accept `any` for a property bag whose types are genuinely open. I do not accept it as the payload of a frame decoder.

**Weak signal.** "any is variant without the template arguments, so it is easier to evolve."

**Follow-up.** What does `get_if` return when the alternative is wrong, compared with `get`?

## Q3. Why is this a dangling view?

```cpp
std::string_view name(std::string("adc"));
```

**Strong answer.** The temporary `string` is destroyed at the end of the full-expression that initializes `name`. `string_view` does not extend lifetime and does not copy. The view's pointer is left at freed storage. Bind the view to a string that outlives it, or to a literal, or store a `string`. The same bug is `string_view v = path.string();` because `path.string()` returns a temporary `string`.

**Weak signal.** "string_view is a string that doesn't allocate, so it copied the characters."

**Follow-up.** Is `string_view` guaranteed to be null-terminated?

## Q4. A `std::visit` lambda returns `std::string` for a `variant<int, std::string>`. How do you make one callable compile for both?

**Strong answer.** The visitor must be invocable for every alternative and the return types must agree, or be unified by the visit rules. A generic lambda with `if constexpr` on the decayed type of the argument returns `std::to_string` for `int` and the string itself for `string`, with an explicit `-> std::string` return type so both branches agree. I do not `std::get<std::string>` inside the visitor and ignore the `int` arm. If a new alternative is added, `visit` fails the build until the lambda handles it. That is the point.

**Weak signal.** "visit picks the matching overload and ignores the rest, like a virtual call."

**Follow-up.** Where does `monostate` fit?

## Q5. You are reviewing numeric parsing of a CAN text log with `std::stoi` on untrusted lines. What do you switch to, and why?

**Strong answer.** `std::from_chars`. It does not throw, does not allocate, and does not consult a locale. The caller checks `ptr` and `ec` and rejects a partial parse. `stoi` throws `invalid_argument` and `out_of_range`, which turns a bad log line into an exception on a path that may be marked exception-free, and it parses a prefix by default in a way teams mishandle. I still range-check the value against the signal's domain after the characters are accepted.

**Weak signal.** "stoi is standard and exceptions are how parse errors should look."

**Follow-up.** What does `from_chars` not handle that `stod` does?

## Q6. A configuration loader checks `filesystem::exists(path)` and then opens the file. What race do you describe, and what path API is still worth using?

**Strong answer.** The file can disappear, be replaced, or change permissions between `exists` and `open`. That is a TOCTOU race. The open itself is the check: handle the error from the open. `exists` is fine for a diagnostic message, not for a security decision. I still use `filesystem::path` so directory separators and `filename()` are not hand-rolled string splits. I do not build a path by concatenating unsanitized `../` segments from the network without a lexical normalization and a root check.

**Weak signal.** "exists then open is the safe sequence."

**Follow-up.** Does `path{"logs/adc.txt"}.filename()` require the file to exist?
