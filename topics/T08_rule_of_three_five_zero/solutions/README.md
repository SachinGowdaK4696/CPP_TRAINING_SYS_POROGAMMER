# T08 Solutions

## 1. Trace

The copy constructor allocates a second array and copies the elements. Two arrays are allocated and two are deleted, one in each destructor. A shallow copy would allocate once and delete twice.

## 2. Fix the code

See [deep_copy_buffer.cpp](deep_copy_buffer.cpp).

- The copy constructor allocates a new array and copies elements.
- Copy assignment allocates the new array first, copies, then deletes the old array. Self-assignment is skipped with `this != &other`, so it does not free the buffer it is reading. The strong-guarantee alternative is copy-and-swap, shown in `examples/copy_and_swap.cpp`.
- Move constructor and move assignment steal the pointer and set the source to `nullptr` with size `0`. The destructor may `delete[]` a null pointer; that is defined and does nothing.
- `fill` on the copy writes the copy's array only.

## 3. System question

The type followed the Rule of Zero. `vector` and the integer already copy, move, and destroy correctly, and the move of `vector` is `noexcept`, so the outer `vector<Packet>` could move packets on reallocation.

A user-declared destructor suppresses implicit move. Packets are then copied on growth. If the log is required, I explicitly default the move constructor and move assignment (`= default`) and keep them `noexcept`, and I still question whether a destructor side effect belongs on a value type that is created and destroyed on the hot path. Logging from a destructor also runs during unwinding and must not throw.
