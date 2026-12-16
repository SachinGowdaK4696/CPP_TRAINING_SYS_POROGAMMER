# T20 Interview

## Q1. Why does `larger(1, 2.0)` fail when `larger` is `template <typename T> T larger(T, T)`?

**Strong answer.** Deduction requires both parameters to produce the same `T`. `1` is `int` and `2.0` is `double`. There is no conversion during deduction for these arguments. The call is ill-formed, which is what I want instead of a silent narrowing. `larger<double>(1, 2.0)` converts the `int` after the template argument is fixed. I do not "fix" the template to take two independent types unless the return type is specified.

**Weak signal.** "Templates always convert arguments the way ordinary functions do."

**Follow-up.** Where would you put a full specialization so every TU sees it?

## Q2. What can a class template do that a function template cannot, regarding specialization?

**Strong answer.** A class template can be partially specialized: `Ring<T, 1>` can have a different body from `Ring<T, N>`. Function templates cannot be partially specialized. You overload them or you dispatch to a class template. A full specialization exists for both and must match the primary declaration exactly. I do not specialize `std` function templates except where the standard explicitly allows it (user specializations of `std::hash` for your own types, for example).

**Weak signal.** "I can partially specialize a function by writing template <typename T> void f<T, int>()."

**Follow-up.** Why is a surprising specialization of a comparison a design bug?

## Q3. What does a non-type parameter change compared with a runtime `limit` argument?

**Strong answer.** `Clamp<int, 10>` and `Clamp<int, 20>` are different types. The limit is a constant expression, so the compiler can see it, a `static_assert` can use it, and the object does not have to store it unless I also keep a copy. A runtime argument is one type and a value that can be wrong at the call. I use a non-type parameter for a buffer size or a protocol field width that is part of the design. I use a runtime value for configuration read from a file. C++17 non-type parameters here are integers and similar, not arbitrary strings.

**Weak signal.** "Non-type parameters are just faster runtime arguments."

**Follow-up.** Can two translation units define `Ring<int, 8>` differently?

## Q4. What does CTAD deduce for `std::pair names{1, 2}` and when do you refuse it?

**Strong answer.** `std::pair<int, int>`, from the constructor arguments. I refuse CTAD when the class has several constructors that would deduce different things, or when the element type should be a base or a different width than the argument (`vector` of `uint8_t` constructed from integers is a classic surprise if a guide exists). I write `std::pair<int, int>` when the surrounding code is already hard to read. Deduction guides are how a library fixes a bad implicit guide. I do not rely on CTAD for a type I have not instantiated in a test.

**Weak signal.** "CTAD is decltype of the first argument and always safe."

**Follow-up.** Does CTAD work for `std::optional` in C++17?

## Q5. An alias template `using IntRing = Ring<int, N>;` is used across a firmware API. A reviewer says to make `IntRing` a derived class so it can be forward-declared. What do you answer?

**Strong answer.** An alias is not a new type and cannot be forward-declared as a class. `Ring<int, N>` is the type. If the API needs an incomplete type, I forward-declare the class template `template <typename T, std::size_t N> struct Ring;` and still name `Ring<int, 8>` where the size matters. A derived class per N would slice the design into fake types and force me to wrap every member. I keep the alias in the header next to `Ring` for readability and I do not pretend it is a distinct ABI type.

**Weak signal.** "using creates a new strong typedef that the linker sees."

**Follow-up.** What header must include the template body, and why?

## Q6. You are reviewing a variable template `template <int N> constexpr int kMask = (1 << N) - 1;` used for protocol fields. What do you require?

**Strong answer.** `N` must be in range for the shift. A signed `1 << N` is undefined when `N` is negative or large enough to overflow `int`. I write the shift on `unsigned` (`1u << N`) and `static_assert` that `N` is between 0 and the width. A variable template is the right shape because each width is a constant. I do not compute masks at runtime with the same shift on a signed input read from the bus. The template does not make a bad shift defined.

**Weak signal.** "constexpr means the shift is safe."

**Follow-up.** How does this relate to `std::is_integral_v`?
