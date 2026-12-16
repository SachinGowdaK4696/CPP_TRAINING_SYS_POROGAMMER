# T06 Inheritance and polymorphism

## Outcome

You can decide when a virtual function is the right tool, delete a derived object through a base pointer only when the destructor is virtual, and use `override` and `final`. You can explain object slicing. You can choose composition when the relationship is "has a", and you know what multiple inheritance costs.

## Why it matters on a system

Hardware stacks grow interfaces: a sensor, a transport, a logger. Inheritance is useful when many types must be used through one stable interface and the set is open. It is the wrong tool when you only want to reuse a few lines. Slicing and a non-virtual destructor are the two defects that survive code review when people treat inheritance as a way to share fields. A lead wants to hear "virtual destructor if it is a polymorphic base" as a reflex.

## The rule

A virtual call uses the dynamic type of the object. The static type of the pointer or reference selects the interface. Call virtual functions through a pointer or reference. A by-value parameter of the base type copies only the base subobject. That copy is **slicing**: the derived parts are not there, and virtual calls on the copy use the base. Slicing is defined. It is still usually a bug. Pass polymorphic objects by reference or by `unique_ptr` / `shared_ptr`.

An abstract interface has at least one pure virtual function (`= 0`). You cannot instantiate the base. The destructor of a polymorphic base is public and virtual, or protected and non-virtual if deletion through the base is forbidden. Deleting a derived object through a base pointer whose destructor is non-virtual is undefined behavior.

`override` makes the compiler reject a function that does not actually override. `final` on a function blocks further overrides. `final` on a class blocks further derivation. Use `final` when you have measured a devirtualization win or you are sealing an API on purpose, not by habit on every class.

```cpp
class Sensor {
 public:
  virtual ~Sensor() = default;
  virtual int read() const = 0;
};

class RailSensor final : public Sensor {
 public:
  int read() const override { return 3300; }
};
```

**Multiple inheritance** is reasonable for pure interfaces (no data, no repeated bases). It gets expensive when two bases share a common ancestor and you need a virtual base to merge the subobject. Construction order is the base-specifier order. Virtual base initialization is the responsibility of the most derived class. Prefer one implementation base plus interfaces, or composition, until you can name why a second implementation base is required.

**Composition** ("has a") keeps the lifetime obvious: a member is constructed with the outer object and destroyed with it. A reference or pointer member is a borrow and must not outlive the target (T02).

## Pitfalls

- A missing `virtual` on a destructor is not diagnosed when you `delete` through the base. Sanitizers often catch it. Do not wait for them.
- Overloading hides base overloads. A derived `void log(int)` hides `Base::log(std::string)` unless you add `using Base::log`. This is name hiding, not overriding.
- Calling a virtual function from a constructor or destructor does not reach the most derived override. During construction the dynamic type is the class whose constructor is running.
- Public data in a base couples every derived class to the layout. Prefer private data and a protected or public interface (NVI is T31).
- Diamond inheritance without a virtual base duplicates the grandbase subobject, so a conversion to the grandbase is ambiguous.

## In this folder

- `examples/virtual_dispatch.cpp` owns a `RailSensor` through `unique_ptr<Sensor>` and relies on the virtual destructor.
- `examples/composition.cpp` gives `Sampler` a `Logger&` instead of inheriting from `Logger`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
