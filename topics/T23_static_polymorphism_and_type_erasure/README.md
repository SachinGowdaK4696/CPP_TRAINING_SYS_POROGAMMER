# T23 Static polymorphism and type erasure

## Outcome

You can implement static polymorphism with CRTP and with a policy template parameter. You can erase a callable's type behind one interface the way `std::function` does. You can sketch an expression template and say what it costs in code size and lifetime. You can choose a virtual call, a template, or type erasure on purpose.

## Why it matters on a system

A sensor read on a 1 ms path does not need a vtable if the concrete type is known at the call. A plugin list or a subscriber queue does need one type to store. The defects are CRTP used as decoration, a type-erased wrapper that allocates per sample, and an expression template that stores references and outlives the arrays. Leads ask what is instantiated per type and what is one runtime object.

## The rule

**CRTP** passes the derived class as a template parameter of the base. The base `static_cast`s `this` to `Derived*` and calls a method the derived class provides. The call is resolved at compile time. There is no vtable for that call and no virtual destructor requirement for that pattern, because you do not delete a `Sensor<Rail>*` through a polymorphic base. You usually do not have a common `Sensor` base at all: `Sensor<Rail>` and `Sensor<Temp>` are unrelated types. That is the point and the limitation. A container of heterogeneous sensors needs a different tool.

**Policy-based design** is a template parameter that supplies behavior: `Gate<Positive>::allow` calls `Positive::accept`. Policies are explicit, testable, and inlined. They are not runtime-switchable. Combine small policies instead of a class hierarchy of features. Stop when the template argument list becomes the API.

**Type erasure** gives unrelated types one owning interface. The example is a small `std::function`: a virtual `Concept`, a templated `Model<F>` that stores the callable, and a `unique_ptr<Concept>`. Each distinct `F` instantiates a `Model`. The call is indirect. Construction allocates. `std::function` adds a small-buffer optimization so tiny callables do not hit the heap, and it is copyable. Use the standard one unless you are teaching the shape or you need a different operation than "call me".

**Expression templates** build a type that represents an operation and evaluates it later:

```cpp
template <typename L, typename R>
struct Add {
  const L& left;
  const R& right;
  int operator[](int index) const { return left[index] + right[index]; }
};
```

`add(a, b)[i]` does not build a temporary array. It stores references and adds on index. That can remove intermediate buffers in numeric code. The reference members dangle if `Add` outlives `a` or `b`. The types get large, compile times grow, and error messages name the expression rather than the line you wrote. This course stops at the sketch. It is not a math library.

**Code size.** Each CRTP derived class and each policy instantiation emits its own `read` or `allow` if they are used. Type erasure emits one `Model` per stored callable type and one indirect call. Virtual hierarchy emits one vtable per concrete class and one indirect call. Measure the hot path and the binary before picking CRTP to "avoid virtuals" that were not hot.

## Pitfalls

- CRTP with a wrong derived argument (`struct Rail : Sensor<Temp>`) compiles until `read_impl` is missing or, worse, silently acts as the other type if the methods happen to match. Keep the inheritance `Sensor<Rail>` next to `struct Rail`.
- Deleting a CRTP base pointer is not a supported design. Do not add a virtual destructor "just in case" and then store the base; you have reinvented dynamic polymorphism badly.
- Type erasure of a reference capture has the same lifetime bug as `std::function` (T17). Erasure does not extend lifetimes.
- Expression templates that store by value copy too much; ones that store references dangle. The evaluating function should take the expression and finish before the operands die.
- Policies that carry state and a static `accept` that reads a global are a hidden coupling. Pass state into `accept` or make the policy a value.

## In this folder

- `examples/crtp_and_policy.cpp` reads a rail sensor through CRTP and filters with a `Positive` policy.
- `examples/type_erasure.cpp` stores a function pointer and a lambda behind `Call` and invokes both.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
