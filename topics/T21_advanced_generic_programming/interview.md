# T21 Interview

## Q1. What does a unary fold `(values + ...)` do with an empty pack?

**Strong answer.** It is ill-formed. There is no initial value to return. A binary fold `(values + ... + 0)` is well-formed and returns `0` for an empty pack. I use the binary form when the function must accept zero arguments, and I pick the identity for the operator: `0` for `+`, `1` for `*`. I do not instantiate a unary fold in a logging helper that is sometimes called with no fields.

**Weak signal.** "An empty fold is zero."

**Follow-up.** Do `&&` folds short-circuit?

## Q2. Why does SFINAE only apply to the signature?

**Strong answer.** Substitution of template arguments into the declaration, including default template arguments and the return type, is the immediate context. A failure there removes the candidate. The function body is instantiated after overload resolution has already chosen the function. A `static_assert` or a missing member inside the body is a hard error, often after a long instantiation stack. `enable_if` belongs on the return type or as a defaulted template parameter. It is a compile-time overload filter, not a runtime branch. `if constexpr` is the tool when you want one function body with discarded statements.

**Weak signal.** "If the body would not compile, the overload is skipped."

**Follow-up.** What does C++20 change about writing this constraint?

## Q3. How does `void_t` detect `size()`?

**Strong answer.** The primary template `HasSize<T, void>` inherits `false_type`. The partial specialization is `HasSize<T, void_t<decltype(declval<T>().size())>>`. When `size()` is valid, `void_t<...>` is `void`, the specialization matches, and it inherits `true_type`. When `size()` is ill-formed, the specialization is discarded by SFINAE and the primary template is used. `declval` is never evaluated. I do not require `T` to be default-constructible just to detect a member.

**Weak signal.** "void_t runs size() at compile time and checks the result."

**Follow-up.** Why would a detection trait that default-constructs `T` be the wrong test for a driver type?

## Q4. `read_id` calls unqualified `id_of(value)` and `value` is `proto::Frame`. Why does it compile without `proto::`?

**Strong answer.** Ordinary lookup from inside the template does not find `id_of`. Argument-dependent lookup, performed when the template is instantiated, searches the associated namespace `proto` because the argument type lives there. That is intentional for customization points: `swap`, hashers, and operators. A qualified call would not find it. I also know the downside: ADL can find a function I did not mean if another associated namespace has the same name. Customization points should be designed, not accidental.

**Weak signal.** "Templates look in every included namespace."

**Follow-up.** What does `using std::swap; swap(a, b);` achieve that `std::swap(a, b)` does not?

## Q5. Two `enable_if` overloads both become true for `int` because one checks `is_integral` and the other checks `is_signed`. What does the call do?

**Strong answer.** If both function templates are viable and neither is more specialized, the call is ambiguous and the program is ill-formed. Constraints must be disjoint, or one overload must be more specialized by a real template parameter difference the partial ordering can see. I do not stack `enable_if` conditions that overlap and then cast at the call to silence the ambiguity. One function with `if constexpr` is clearer when the body is the only difference.

**Weak signal.** "The compiler picks the first one in the header."

**Follow-up.** Where would you put a `static_assert` instead of SFINAE?

## Q6. A serialization trait is specialized for every protocol struct by hand, and a new struct silently does nothing because the primary template is empty. What do you change?

**Strong answer.** The primary template should be a hard error: `static_assert` on a dependent false, or a missing member that fails when instantiated, so a new struct does not compile until it opts in. Detection with `void_t` is for optional behavior ("if it has `serialize`, call it"). A closed protocol should not have an empty default that drops fields. I would rather have an explicit list of frame types in a variant (T19) than an open trait that fails open. ADL customization is acceptable when the function lives in the struct's namespace and a test instantiates every frame type in the tree.

**Weak signal.** "The primary template should do nothing so unknown types are ignored."

**Follow-up.** How do you test that a new frame was actually registered?
