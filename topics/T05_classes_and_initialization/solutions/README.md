# T05 Solutions

## 1. Trace

Constructors run in declaration order: `a_` then `b_`. The mem-initializer list order does not change that. Destructors run in reverse: `b_` then `a_`. `examples/init_order.cpp` prints this for `first_` / `second_`.

## 2. Fix the code

See [const_member.cpp](const_member.cpp). `id_` is initialized in the member-initializer list. `name_` is move-constructed from the parameter. Getters are `const` and return `const std::string&` so a `const Sensor` cannot hand out a mutable alias to its name. Returning `std::string&` from a const method would not compile, and returning a non-const reference from a non-const method invites a caller to break an invariant.

## 3. System question

`open_default(115200)` constructs a temporary `Port` and configures hardware as a side effect of a conversion the caller may not see. That is a surprising way to touch a device, and the temporary is destroyed at the end of the full-expression, which may shut the port down immediately if the destructor closes it.

Make the constructor `explicit`, so the call site must say `Port{115200}`. Prefer not to configure hardware in a silent conversion at all: a factory function with a name (`Port::open`) makes the side effect obvious and gives you a place to return an error if the baud rate is illegal or the device is busy.
