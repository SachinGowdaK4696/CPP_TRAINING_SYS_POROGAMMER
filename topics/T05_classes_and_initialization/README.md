# T05 Classes and initialization

## Outcome

You can write a constructor that initializes members in the member-initializer list, predict construction and destruction order, mark a one-argument constructor `explicit`, and delegate to another constructor without initializing the same member twice. You can keep a member function `const` when it does not modify observable state.

## Why it matters on a system

A device object often owns a file descriptor, a name, and an id that must never change. If those are assigned in the constructor body, a `const` member will not compile, a reference member will not compile, and any member that was already constructed gets constructed twice in spirit: once by the implicit default constructor, then by assignment. That default construction is not free for types that allocate, and it is impossible for types that cannot be default-constructed. Initialization order bugs show up when one member's constructor reads another member that has not been constructed yet.

## The rule

Bases are initialized in base-specifier order, then non-static data members in **declaration order**, not in the order written in the initializer list. The list should still be written in declaration order so a reader is not lied to. Destructors run in reverse order.

A member that is omitted from the list is default-initialized (class type) or left with an indeterminate value (built-in type) unless it has a default member initializer. Prefer a default member initializer for a constant default, and use the list when the value comes from a constructor argument.

```cpp
class Sensor {
 public:
  Sensor(std::string name, int id) : name_(std::move(name)), id_(id) {}
  int id() const { return id_; }
 private:
  std::string name_;
  const int id_;
};
```

`id_` is `const`. It can be initialized. It cannot be assigned later.

`explicit` on a constructor that can be called with one argument stops implicit conversions. `void log(Millivolts); log(3300);` will not compile if the constructor is `explicit`. That is what you want for a unit type. Call `log(Millivolts{3300})`.

A **delegating constructor** calls another constructor of the same class in the initializer list, and that call is the entire initializer list. The target constructor runs to completion, including its body, before the delegating body runs. Do not also name members beside the delegation.

A `const` member function promises not to modify non-mutable members. It can be called on a `const` object. `mutable` is for a cache that is not part of the observable value, and it is a review comment if it hides a lock or a counter that callers would not expect to change.

## Pitfalls

- Reading `second_` from `first_`'s constructor is undefined if `second_` is declared later: its lifetime has not started. Reorder the members, or stop the dependency.
- Assigning members in the body instead of initializing them default-constructs them first. For `std::string` that is a waste. For `const int` it does not compile.
- A delegating constructor that also lists a member is ill-formed.
- Virtual calls from a constructor call the override of the class currently under construction, not the most derived override. T06 is the polymorphism topic; the practical rule is to avoid virtual calls in constructors and destructors.
- The order of dynamic initialization of namespace-scope objects in *different* TUs is unspecified. Do not call a function from another TU's global constructor and expect that TU's globals to exist.

## In this folder

- `examples/init_order.cpp` writes the initializer list as second-then-first and prints construction in declaration order: `first`, then `second`, then the destructor in reverse. The program's exit code checks the labels, not the printed order.
- `examples/explicit_and_delegate.cpp` uses a delegating default constructor and an `explicit` converting constructor.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
