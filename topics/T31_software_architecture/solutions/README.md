# T31 Solutions

## 1. Trace

`unique_ptr`'s destructor deletes the pointer. That instantiation needs a complete `Impl` so it can call the right destructor and `sizeof`. If `~Device` is inline in the header while `Impl` is incomplete, the program is ill-formed, or worse, undefined on some older modes of the bug. Defining `~Device` in the `.cpp` after `Impl` is complete is the fix. Clients of the header do not recompile when a private field of `Impl` changes, and they do not include `Impl`'s headers. `examples/pimpl_device.cpp` keeps that order inside one file so the course can build a single translation unit.

## 2. Fix the code

See [inject_logger.cpp](inject_logger.cpp). `Log` is the abstraction. `MemoryLog` is the test double and the production stand-in for this exercise. `Sampler` stores a reference and writes through it. The test reads `last()` instead of stdout. The reference is a borrow: `MemoryLog` must outlive `Sampler`.

## 3. System question

I would write the dependency-inversion and interface-segregation questions: CAN, the filesystem, and the CLI do not need the whole board, they need a GPIO operation. Give them a `Gpio&` or a tiny `Pin` interface. `Board` owns the pins and passes them down. The CAN stack does not include the CLI header.

The single-responsibility question is the one I would put on `Board` itself: it has become the reason every feature changes. Layering follows the includes. A lower-level pin driver does not include the CLI. The review fails if the include graph is a clique.
