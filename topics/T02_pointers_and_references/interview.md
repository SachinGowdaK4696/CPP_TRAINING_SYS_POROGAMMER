# T02 Interview

## Q1. What does `const` attach to in `const int* const p`?

**Strong answer.** The `int` is const and the pointer is const. I cannot write through `p` and I cannot reseat `p`. `const int*` still allows reseating. I read the declaration from the name outward, or from right to left, so the second `const` sticks to the pointer.

**Weak signal.** "Const pointer means the value doesn't change" without saying which of the two consts failed.

**Follow-up.** Can you pass `int*` to a function that takes `const int*`? The other way?

## Q2. Why is `void f(char buf[64])` not a bounds-checked parameter?

**Strong answer.** The parameter type decays to `char*`. The `64` is not part of the type and the compiler does not pass a length. Inside `f` I need a separate count, or a reference to an array `char (&buf)[64]`, which really is a different type and will not accept a pointer. Decay is why so many C APIs take a pointer and a size.

**Weak signal.** "Arrays and pointers are the same thing."

**Follow-up.** What does `sizeof` on the parameter report, compared with `sizeof` on the caller's array?

## Q3. Which of these dangles?

```cpp
const int& pick(const int& a, const int& b) { return a > b ? a : b; }
const std::string& label() { return std::string("temp"); }
```

**Strong answer.** `pick` is safe only while the caller's objects outlive the returned reference. It returns an existing object, not a temporary created inside `pick`. `label` returns a reference to a temporary destroyed at the end of the return. Any use of that reference is undefined. Lifetime extension does not apply to the return value; it applies when a local reference is bound directly to a temporary.

**Weak signal.** "Both are fine because const references extend lifetime."

**Follow-up.** What changes if `pick` takes its arguments by value?

## Q4. A callback table stores `void (*)(void*)` and a context pointer. The context is the address of a stack `Session` in the function that registered the callback. When is that legal?

**Strong answer.** Only if the callback cannot run after `Session` is destroyed. Registration that outlives the function is a dangling pointer. I either keep `Session` in a scope that encloses the whole wait, or the context owns heap state whose lifetime I join before teardown. I do not "fix" this by allocating and leaking. The function-pointer call itself is fine when the type matches.

**Weak signal.** "Stack addresses are stable for the process."

**Follow-up.** Why is a `void*` context harder to review than a typed reference plus a template?

## Q5. You are reviewing production code that checks `if (p == NULL)` and also overloads `void log(int)` and `void log(char*)`. What is the defect?

**Strong answer.** `NULL` may be `0`, an `int`. Overload resolution can select `log(int)` for `log(NULL)`. `nullptr` has type `std::nullptr_t` and prefers the pointer overload. I want `nullptr` in every new pointer check, and I want the integer overload to take a type that is not a graveyard for null.

**Weak signal.** "NULL and nullptr are the same bits."

**Follow-up.** Is a null reference something you can observe with a check?

## Q6. A DMA completion path hands you `uint8_t* data` and `size_t n`. How do you describe the contract in review?

**Strong answer.** This is a borrow. The pointer is valid only until the buffer is recycled, which might be the next descriptor submit. I do not store `data` in a member unless I also store the generation or I copy the bytes I need. Arithmetic stays inside `[data, data + n)`, and `data + n` is not dereferenced. If `n` can be zero, `data` may still be non-null or it may be null; the project picks one and tests it. I do not assume the buffer is aligned for a `uint32_t` load unless the allocator documented that.

**Weak signal.** "I'll wrap it in a `std::string` so it is safe" without saying that the copy is the point, and that the copy must finish before reuse.

**Follow-up.** What changes if the device can write the buffer concurrently with your parse?
