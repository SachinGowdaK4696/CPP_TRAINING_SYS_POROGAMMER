# T06 Interview

## Q1. When is deleting through a base pointer undefined behavior?

**Strong answer.** When the dynamic type is derived and the base destructor is not virtual. The derived destructor and member destructors are not required to run. If the base is meant to be used polymorphically, its destructor is public and virtual. If deletion through the base should be impossible, make the destructor protected and non-virtual and do not hand out owning base pointers.

**Weak signal.** "Undefined only if the derived class has data members."

**Follow-up.** What does `std::unique_ptr<Base>` call when it goes out of scope?

## Q2. What is slicing?

**Strong answer.** Copying or assigning a derived object into a base object by value keeps only the base subobject. Later virtual calls use the base version. It is defined behavior and it drops the derived state. I pass a `Base&`, a `const Base&`, or an owning pointer. I do not take polymorphic parameters by value.

**Weak signal.** "Slicing is when the vtable gets corrupted."

**Follow-up.** Does passing `Derived` to a function taking `const Base&` slice?

## Q3. What does `override` buy you on this function?

```cpp
struct Base { virtual void start(int); };
struct Derived : Base { void start(long) override; };
```

**Strong answer.** It does not compile, and that is the point. `start(long)` does not override `start(int)`; it hides it. Without `override` the code compiles and a virtual call through `Base*` still runs `Base::start(int)`. I want the mismatch to be a build error. The fix is to match the signature exactly, including ref-qualifiers and `const`.

**Weak signal.** "override just documents that the function is virtual."

**Follow-up.** What else besides the parameter type has to match?

## Q4. A `Sampler` inherits from `Logger` so it can call `log`. What do you recommend instead, and why?

**Strong answer.** `Sampler` is not a logger. Inheritance here is reuse, and it publishes `Logger`'s API as `Sampler`'s API. I compose: `Sampler` holds a `Logger&` or a `std::function` for the log line. The lifetime of the logger is then an explicit borrow or an owned member. I reach for inheritance when I need substitutability through a base interface, not when I need a helper.

**Weak signal.** "Inheritance is fine because log is protected."

**Follow-up.** When would an abstract `LogSink` base still be justified?

## Q5. You are reviewing a class that inherits two concrete bases, both of which inherit `Device`, and the author added no virtual inheritance. What do you ask?

**Strong answer.** I ask whether a `Device` subobject should exist once or twice. Without a virtual base there are two, and converting a pointer to `Device*` is ambiguous. Virtual inheritance merges them, and the most derived class must initialize that virtual base. I also ask whether either concrete base should be an interface with no data instead. Two polymorphic implementations glued together is often a composition problem: the outer object owns two devices.

**Weak signal.** "Multiple inheritance is illegal in good C++."

**Follow-up.** Who initializes a virtual base?

## Q6. `final` is on every derived class in a driver stack. What is your review comment?

**Strong answer.** `final` seals the class and can help the compiler devirtualize when the static type is the derived type. On a pointer to the base it does not remove the virtual call. Sprinkling `final` everywhere blocks tests that substitute a fake derived class and blocks product variants. I want `final` where a type is intentionally closed, or where a profile says the devirtualization matters. I do not want it as a style default that fights the reason the base is virtual.

**Weak signal.** "final makes all virtual calls as fast as direct calls."

**Follow-up.** How would you measure whether a virtual call is actually hot?
