# T05 Interview

## Q1. In what order are members initialized and destroyed?

**Strong answer.** After bases, in base-specifier order, non-static members are initialized in declaration order. The order of the mem-initializer list does not control that. Destructors run in the reverse order. I write the initializer list in declaration order so the next reader does not think the list is the rule.

**Weak signal.** "They initialize in the order I write them in the constructor."

**Follow-up.** What happens if the constructor of member `a` reads member `b` declared below it?

## Q2. Why mark a single-argument constructor `explicit`?

**Strong answer.** It stops the compiler from converting an argument implicitly. A `Millivolts` constructed from `int` should not let `log(3300)` compile as if a bare int were a voltage. The caller writes the conversion where it is intended. The same keyword on a conversion operator blocks the implicit conversion the other way.

**Weak signal.** "explicit means the constructor is not generated automatically."

**Follow-up.** Does `explicit` change how `Millivolts{3300}` works?

## Q3. Why does this class fail to compile, and what is the smallest fix?

```cpp
class Sensor {
 public:
  Sensor(std::string name, int id) { name_ = name; id_ = id; }
 private:
  std::string name_;
  const int id_;
};
```

**Strong answer.** `id_` is const, so it must be initialized, not assigned. Even `name_` is default-constructed and then assigned. Move both into the member-initializer list: `: name_(std::move(name)), id_(id)`. The body can stay empty. A reference member has the same restriction as `const`.

**Weak signal.** "Remove const from id_ so the assignment works."

**Follow-up.** What changes if `name` is `std::move`d into `name_` versus copied?

## Q4. A default constructor is written `Widget() : Widget(0) {}`. What runs, and what must the initializer list not contain?

**Strong answer.** This is a delegating constructor. `Widget(int)` runs completely, including its body, and only then does the body of `Widget()` run. The initializer list of the delegating constructor contains only the delegation. Naming a member as well is ill-formed. I use this so the default and the valued constructor cannot drift into two different initialization paths.

**Weak signal.** "Both constructors initialize the members, so the int constructor runs and then the defaults overwrite it."

**Follow-up.** Can the delegating body read the members?

## Q5. You are reviewing a driver object whose constructor opens a device and whose member `buffer_` is declared above `fd_`, while the initializer list opens the fd first and then allocates the buffer from a size read through that fd. What do you flag?

**Strong answer.** Declaration order is the real order. If `buffer_` is declared first, its constructor runs before `fd_` exists, so it cannot legally use the fd. I reorder the members so the fd is declared first, or I open the device in the body after both are initialized to a known empty state. I also want a failure path that does not leave a half-open object: if open fails, throw or return an error before the object exists (T24). A constructor that succeeds must mean the object is usable.

**Weak signal.** "Initialization lists run top to bottom as written, so the fd is ready."

**Follow-up.** How do you make "open failed" visible to the caller without a zombie object?

## Q6. When is a `const` member function the wrong promise?

**Strong answer.** When the function changes something a caller can observe: a counter included in equality, a buffer it hands back for mutation, a file position. `mutable` to silence the compiler on a logically-const cache is acceptable only with a comment and, if it is shared, a synchronization story. I do not mark a function `const` and then `const_cast` the members. A lead treats `const_cast` on an object that was born const as undefined behavior waiting for a write.

**Weak signal.** "const is only documentation; mutable everywhere keeps it compiling."

**Follow-up.** Can you call a non-const method on a member from a const method?
