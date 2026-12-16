# T09 Move semantics and value categories

## Outcome

You can name the value categories that show up in real code, explain what `std::move` actually does, and leave a moved-from object in a state you are willing to destroy or assign to. You return locals by value and you do not `std::move` them on the way out. You can point at a C++17 prvalue initialization that needs neither a copy nor a move.

## Why it matters on a system

Large buffers and frames should change owners without a byte copy. The bugs are the opposite of "we forgot to move": `std::move` on a local return that blocks elision, a use of a moved-from buffer as if it still held the frame, and a stored `T&&` member that bound to a temporary which is already gone. Leads listen for "valid but unspecified" and for the difference between an rvalue reference and a cast.

## The rule

A **glvalue** is an expression that refers to an object or function. An **lvalue** is a glvalue you can take the address of in the usual way: a name, a returned lvalue reference. An **xvalue** ("expiring") is a glvalue that designates an object whose resources can be reused, typically the result of a cast to an rvalue reference. A **prvalue** is a pure value that initializes an object, such as `42` or a call that returns `T` by value. Prvalues and xvalues together are **rvalues**.

`std::move(expr)` is a `static_cast<T&&>`. It does not move anything. It produces an xvalue so that overload resolution can select a constructor or assignment operator that steals resources. If no such overload exists, the copy is used, or the program does not compile.

A moved-from standard library object is **valid but unspecified**. You may destroy it, assign to it, or otherwise call functions that have no precondition. You may not assume it is empty, zero, or equal to its old value. `std::string` on libstdc++ is left empty, and that is a quality of implementation, not a contract. Vector's move leaves the source empty because the standard says so for `vector`. Know which types promise that. Your own types should document the empty state.

**RVO / NRVO.** Returning a local automatic object by value is a candidate for copy elision. Since C++17, a prvalue is materialized directly in the result object: **guaranteed copy elision**. `Immobile make() { return Immobile{7}; }` compiles even when copy and move are deleted, because neither is required. Named return value optimization (returning the name of a local) is still optional. Do not write `return std::move(local);`. That turns the local into an xvalue, forces a move, and prevents NRVO.

```cpp
std::string make_label(int id) {
  std::string label = "sensor-";
  label += std::to_string(id);
  return label;
}
```

Use `std::move` when you have a named object you will not use again and you are passing it onward: into a container, into a data member, or into a function that takes `T&&` or `T` by value. Do not `std::move` a `const` object and expect a move. The cast yields `const T&&`, which binds to the copy constructor's `const T&`.

## Pitfalls

- A member of type `T&&` is an rvalue reference, not a forwarding reference. Forwarding references exist only where `T` is deduced (T10). An rvalue-reference member bound to a temporary dangles as soon as the full-expression ends.
- After `std::move`, the source is still an object. Reading it under a precondition ("non-empty", "open file") is a bug even when it does not crash.
- Moved-from is not "null" for every type. A moved-from `int` is just an `int`; move copies it. Moving only changes meaning for types that define move operations.
- `std::move` on a return value of a function that already returns by value can inhibit elision and add a move. Take the return by value and let the caller move if they need to pass it on.

## In this folder

- `examples/move_and_restore.cpp` moves a `std::string` and then assigns a new value to the source. It does not read the moved-from string before that assignment.
- `examples/guaranteed_elision.cpp` returns an immovable type by value. Copy and move are deleted and the program is still well-formed in C++17.
- Exercises: [exercises/README.md](exercises/README.md).

C++20 does not change guaranteed elision of prvalues. It adds more implicit moves in return statements in some cases; the advice to return the local by name stays.

Interview checkpoint: [interview.md](interview.md).
