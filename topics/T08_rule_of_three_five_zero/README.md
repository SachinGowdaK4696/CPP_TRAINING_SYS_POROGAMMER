# T08 Rule of Three, Five, and Zero

## Outcome

You know which special member functions the compiler will declare, when declaring one of them suppresses the others, and how to copy a resource so two objects do not free it twice. You can implement copy-and-swap, and you prefer the Rule of Zero when every member already manages itself.

## Why it matters on a system

A hand-rolled buffer, a file descriptor, or a callback registration is a resource. The compiler-generated copy copies the pointer or the descriptor number. Both objects then release it. That is a double free or a double close, and double close is worse than it looks because the descriptor number may already have been reused. The Rule of Five is how you stop that. The Rule of Zero is how you avoid writing it: hold a `vector`, a `string`, or a `unique_ptr`, and let those members be the special functions.

## The rule

The special members are the destructor, copy constructor, copy assignment, move constructor, and move assignment.

**Rule of Three.** If you need a custom destructor, copy constructor, or copy assignment to manage a resource, you almost certainly need all three. The classic reason is a raw owning pointer.

**Rule of Five.** Once the type is movable, define or `= delete` the move constructor and move assignment as well. A user-declared destructor or copy operation suppresses implicit moves. The type then "moves" by copying, which may surprise a caller who wrote `std::move` expecting a steal. If the resource cannot be shared, `= delete` the copies and write the moves (that is the `unique_ptr` shape from T07).

**Rule of Zero.** If every member obeys the rule itself, declare none of the five. The compiler generates them, and they do the right thing. This is the design you want for ordinary domain types.

**Deep copy** allocates new storage and copies the values. **Shallow copy** copies the pointer. Shallow copy is correct only when no object owns the target, or when ownership is shared and the last owner releases (a control block, T11).

**Copy-and-swap** implements assignment as pass-by-value plus `swap`:

```cpp
Buffer& operator=(Buffer other) noexcept {
  swap(other);
  return *this;
}
```

The parameter is copy-constructed or move-constructed by the caller. `swap` exchanges pointers. The destructor of `other` releases the old resource. Self-assignment works: the parameter is a copy, so you never free the only buffer before reading it. The strong guarantee holds if the copy throws before `swap` runs: the target is unchanged.

Self-assignment on a naive `delete[] data_; data_ = new ...` implementation is a bug if you delete first and the source is `*this`. Check `this != &other`, or copy first into a new pointer and delete afterwards, or use copy-and-swap.

## Pitfalls

- Declaring a destructor to add a log line suppresses implicit move. Containers will copy your type. If a copy is expensive or deleted, you just made every `vector` reallocation worse or ill-formed. Default the destructor (`= default`) in the header's class body if you only want it for a key function, and check whether moves are still generated. A user-declared destructor, even `= default` out of line, suppresses implicit move in the cases the standard lists: a user-declared destructor prevents implicit move declaration.
- `noexcept` on move matters. `vector` only uses your move during reallocation when the move is `noexcept`; otherwise it copies to keep the strong guarantee. A throwing move is a design problem.
- Copy-and-swap assignment should be `noexcept` only if `swap` is and the by-value parameter's construction is not inside the function. Construction of the parameter happens in the caller. Mark `swap` and the move operations `noexcept`. Marking the by-value assignment `noexcept` is a lie if the copy constructor can throw... Actually if copy throws, it throws at the call site before the function is entered. The function body itself doesn't throw. So `operator=(Buffer other) noexcept` is OK if swap is noexcept. The assignment expression can still throw during parameter initialization. `noexcept` on the function doesn't cover the parameter construction. That's a subtle point. If I mark it noexcept and the body doesn't throw, it's correct. The copy throw happens before the call. Good.

Wait: if I mark operator= noexcept and someone uses std::is_nothrow_assignable, copy assignment might be considered nothrow incorrectly? 

From standard: the assignment operator's noexcept specification doesn't include the initialization of parameters... Actually `noexcept` on a function means the function must not throw. Parameter initialization is part of the caller. `std::is_nothrow_copy_assignable` checks whether the assignment expression is non-throwing, which includes constructing the parameter if the parameter is by value!

Let me check. [expr.unary.noexcept] and is_nothrow_copy_assignable: it checks `noexcept(declval<T&>() = declval<const T&>())`. For `operator=(Buffer other)`, the assignment from const Buffer& will copy-construct `other`. If copy ctor can throw, the expression can throw, so is_nothrow_copy_assignable is false even if the function is marked noexcept. The noexcept on the function says the body won't throw. If the copy throws, the noexcept function was never entered. Good.

But if the function is noexcept and something in the body throws, std::terminate. Our body only swaps. OK.

- Defaulted copy of a type that contains a raw pointer is shallow. Code review looks for `T*`, `int fd`, and bare `new` in a class that is still copyable.

## In this folder

- `examples/copy_and_swap.cpp` is a Rule of Five buffer. Self-assignment goes through the by-value operator.
- `examples/rule_of_zero.cpp` copies and moves a struct of `string` and `vector` with no custom special members. The example does not inspect the moved-from `string`; it only uses the destination.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
