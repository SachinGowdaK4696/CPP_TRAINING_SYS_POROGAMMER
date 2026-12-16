# T32 Design patterns

## Outcome

You can recognize Factory, Strategy, Observer, State, Adapter, Facade, Command, Object Pool, Reactor, and double buffering as answers to specific forces. You can implement the small ones without a framework. You can refuse a pattern that adds a virtual call and a heap allocation to a problem a function would solve.

## Why it matters on a system

Patterns are a shared vocabulary for review. They are also how a simple driver becomes a forest of interfaces. A lead wants the force: "the set of sensors is chosen at startup" justifies a factory. "We might someday swap the algorithm" does not justify a strategy hierarchy that has one implementation.

## The rule

- **Factory.** A function returns a `unique_ptr` to an interface and hides the concrete type. The caller does not `new Rail` in the middle of policy code. A factory that is a chain of `if` names is fine when the set is small.
- **Strategy.** The algorithm is an object or a template parameter you can replace. Virtual strategy is runtime. A template policy (T23) is compile-time. Use runtime when the choice is data.
- **Adapter.** A small function or object converts one type into the type a legacy API expects, so the rest of the code does not speak the legacy shape. `adapt(Volts) -> LegacyVolts` is the whole pattern.
- **Facade.** One type with a few methods in front of a cluster of devices. The facade is allowed to know the cluster. Callers are not. It becomes a problem when it grows into the `Board` god object from T31.
- **Observer.** Subjects keep a list of callbacks and notify them. The lifetime of each callback is the review: unsubscribe before the observer dies, and do not call out under a lock (T31). `std::function` is the C++ tool and it can allocate.
- **State.** Behavior changes with the mode. A `Mode` virtual, or a private enum and a `switch`, both work. The enum wins when the states are a closed set and the transitions are the bug you care about. Invalid transitions should fail visibly.
- **Command.** An object that stores a request so it can be queued, logged, or run later. A command queue is a bounded queue of work, not an unbounded `std::vector` of heap commands on the real-time path.
- **Object pool.** A fixed set of reusable slots (T13). Acquire fails when the pool is empty. Release returns a slot. It is the pattern form of "do not allocate on the hot path".
- **Reactor.** One loop waits for readiness (epoll in T35, a condition variable, a set of file descriptors) and dispatches handlers. Handlers stay short. The reactor thread does not do the heavy decode if that decode can miss the next readiness event. Queue the work.
- **Double buffering.** The writer fills the back buffer. `publish` swaps front and back. Readers see a stable front. The swap must be synchronized if the reader is another thread: a mutex, or an atomic index with a release store. An unsynchronized swap is a data race. The example is single-threaded so the swap is just the layout.

```cpp
void publish() { std::swap(front_, back_); }
```

## Pitfalls

- A factory that returns a raw owning pointer. Return `unique_ptr`.
- Observer lists that capture references to stack objects and outlive them.
- State machines with a default branch that ignores unknown events. Count a fault.
- Object pools that hand out a slot and never check double-release.
- Double buffering without a rule for which side the reader may touch. Both sides are not free for both roles after a swap.
- Naming a pattern in a comment and implementing something else. The vocabulary only helps if the structure matches.

## In this folder

- `examples/factory_strategy_adapter.cpp` builds a sensor, scales it through a `Scale`, and adapts the result to a legacy whole-volt struct.
- `examples/observer_state_buffer.cpp` notifies a subscriber, holds a sample in `Holding` mode, and publishes a swapped front value.
- Exercises: [exercises/README.md](exercises/README.md).

Facade, Command, and Reactor are in the lesson because a compiling sketch of each would repeat the factory, the queue from T28, and epoll from T35. Use those names in review when the structure matches.

Interview checkpoint: [interview.md](interview.md).
