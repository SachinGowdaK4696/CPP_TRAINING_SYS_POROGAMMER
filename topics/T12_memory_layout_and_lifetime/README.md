# T12 Memory layout and object lifetime

## Outcome

You can account for alignment and padding, start and end an object's lifetime with placement new and an explicit destructor, and say which types are trivial. You know the strict-aliasing rule well enough to avoid type punning through a wrong pointer. You know when a temporary's lifetime is extended, and when a member reference does not extend it.

## Why it matters on a system

Protocol structs, DMA buffers, and memory-mapped mailboxes are layout problems. A compiler may insert padding. A cast from a byte buffer to a `uint32_t*` may be misaligned or an aliasing violation. Placement new is how a pool constructs an object in storage you already own. Getting the lifetime wrong is a use-after-lifetime bug that optimizers are allowed to break. Leads ask where the object's lifetime starts and ends, not only where the bytes are.

## The rule

**Storage** is the bytes. **Lifetime** is the period during which you may use the object. Automatic objects live for the block. Static objects live for the program. Thread-local objects live for the thread. Dynamic objects live until `delete` or until an allocator destroys them.

**Alignment** is the required multiple of an object's address. `alignof(T)` reports it. `alignas` raises the alignment of a declaration. Misaligned access is undefined on many architectures and merely slow on x86.

**Padding** is the unused bytes a compiler inserts so members and the struct itself satisfy alignment. The order of members changes `sizeof`. A wire protocol that `memcpy`s a host struct is copying padding and host endianness (T03). Serialize fields explicitly unless you have a packed layout you have tested with `static_assert` on `sizeof` and `offsetof`. `#pragma pack` is an implementation extension with ABI consequences.

**Trivial** types have trivial special members. A trivially copyable type may be copied with `memcpy` as bytes. That is the sanctioned way to treat an object as a byte image. `std::is_trivially_copyable` is the check. A type with a user-defined destructor or a `std::string` member is not a byte blob.

**Placement new** constructs an object in existing storage:

```cpp
alignas(Sample) unsigned char storage[sizeof(Sample)];
auto* sample = new (storage) Sample{42};
sample->~Sample();
```

You must call the destructor yourself before reusing the storage if the type is not trivial. You must not also `delete` that pointer unless the placement form was the allocating one. Ending the lifetime and then using the pointer is undefined.

**Strict aliasing.** An object may be accessed through a pointer to its type, to a signed/unsigned variant of its type, to a character type (`char`, `unsigned char`, `std::byte`), or through a few other standard cases. Casting a `float*` to `int*` and reading it is undefined unless you go through `memcpy` or, in C++20, `std::bit_cast`. Character pointers may inspect object representation. Do not pun protocol buffers by casting the buffer to a struct type unless the struct is trivially copyable, the alignment holds, and you are in a context where that cast is allowed (C++17 does not have `std::start_lifetime_as`; that is C++23). In C++17, `memcpy` into a real `Frame` object is the portable read.

**Lifetime extension.** A temporary bound to a local `const` reference or rvalue reference lives until that reference goes out of scope. A temporary bound to a reference parameter lives until the end of the full-expression of the call. A temporary bound to a reference member in a constructor lives until the constructor finishes, not until the outer object dies. Returning that member later dangles.

## Pitfalls

- `offsetof` is defined for standard-layout types. It is not a tool for classes with virtual functions or mixed access specifiers in the general case (the standard restricts it to standard-layout).
- Placement new into storage that is too small or too weakly aligned is undefined.
- Forgetting the explicit destructor of a non-trivial type in a pool leaks resources and, for types with side effects, skips them.
- `reinterpret_cast<T*>(bytes)` does not by itself start a `T`'s lifetime in the abstract machine. Optimizers may assume a `T` exists only if its lifetime started.
- A `const` reference data member bound to a constructor argument that is a temporary does not keep the temporary. Store a value.

## In this folder

- `examples/layout_and_placement.cpp` static-asserts that `Frame` is trivially copyable and larger than the sum of its interesting bytes, then placement-news a `Sample` into aligned storage and destroys it.
- `examples/lifetime_extension.cpp` binds a local const reference to a function's returned temporary. The copy into `owner` happens while the temporary is still alive.
- Exercises: [exercises/README.md](exercises/README.md).

`std::start_lifetime_as` (C++23) is the explicit way to start lifetime in a byte buffer. This course stays on C++17 and uses placement new or `memcpy` into a real object.

Interview checkpoint: [interview.md](interview.md).
