# T31 Software architecture and design

## Outcome

You can apply SOLID as review questions rather than as slogans. You can hide a device behind PIMPL, keep a customization point private with NVI, and inject a dependency instead of constructing it inside the class that uses it. You can separate layers so a protocol decoder does not include a GPIO header, and you can say when an event or a data-oriented layout is the better shape.

## Why it matters on a system

A driver that includes every board header to log one line cannot be tested and cannot be reused on the next board. A public virtual function that subclasses override while also calling each other becomes an accidental protocol. A lead looks at who is allowed to depend on whom, and at whether the hot data is laid out for the CPU or for a class diagram.

## The rule

**SOLID**, as questions:

- **Single responsibility.** Does this type have one reason to change? A frame decoder that also opens a socket has two.
- **Open/closed.** Can you add a sensor without editing a switch that lists every sensor? A closed switch is fine when the set is closed and you want the compiler to notice a missing case. Do not invent a hierarchy for three cases.
- **Liskov.** Can a derived sensor be used wherever the base is used without surprising the caller? A derived `read` that throws when the base promised an error code breaks this.
- **Interface segregation.** Does the caller depend on methods it does not use? Split the interface.
- **Dependency inversion.** Does the high-level policy depend on an abstraction the low-level detail implements? `Sampler` takes a `Log&`. It does not construct a `FileLog`.

**Dependency injection** is passing the collaborator in. The test supplies a fake. The production `main` supplies the real one. Constructing a singleton inside the method is the opposite.

**PIMPL** (pointer to implementation) puts the heavy members in a type defined in the `.cpp`. The header holds a `unique_ptr` to an incomplete type. Clients recompile less often when private fields change, and the header does not include the device headers. The cost is a heap allocation and an extra indirection. The destructor must be defined where `Impl` is complete, or `unique_ptr` instantiates `delete` on an incomplete type.

```cpp
class Device {
 public:
  Device();
  ~Device();
 private:
  struct Impl;
  std::unique_ptr<Impl> impl_;
};
```

**NVI** (non-virtual interface) makes the public function non-virtual and the customization private and virtual. The public function is where preconditions, locking, and logging live once. Overrides cannot skip them. The example's `read` calls `read_impl`.

**Layering.** A lower layer does not include a higher layer. The decoder does not know about the CLI. The HAL does not know about CAN signal names. Dependencies point toward the stable abstraction.

**Event-driven** code reacts to readiness (a file descriptor, a queue, a timer) instead of polling in a tight loop on a thread per device. The reactor in T32 and epoll in T35 are that shape. Events still need a bound. An unbounded callback list is not an architecture.

**Data-oriented** design starts from the bytes the hot loop touches (T30) rather than from a hierarchy of objects. It is compatible with a small number of types at the boundary. It is not an excuse to erase every invariant.

## Pitfalls

- PIMPL of a type that is created on the 1 ms path, when the allocation is the problem you just hid.
- NVI with a public virtual as well, so callers bypass the wrapper.
- Injecting `shared_ptr` to everything so lifetime questions are "solved" by cycles (T11).
- A layer diagram that the includes do not match. The include graph is the architecture you have.
- SOLID used to reject a three-line function that is fine.

## In this folder

- `examples/pimpl_device.cpp` keeps `Impl` out of the class body the caller uses. In a real split, `Impl` would live only in the `.cpp`. The destructor is defined after `Impl` is complete.
- `examples/nvi_sensor.cpp` exposes `read` and hides `read_impl`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
