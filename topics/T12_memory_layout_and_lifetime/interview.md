# T12 Interview

## Q1. What is the difference between storage and lifetime?

**Strong answer.** Storage is the memory that can hold an object. Lifetime is the interval during which that object exists and may be used. Automatic, static, thread, and dynamic storage durations name how long the storage lasts. Placement new starts lifetime in storage you already have. An explicit destructor or `delete` ends it. Using the object outside that interval is undefined even if the bytes are still there.

**Weak signal.** "If the pointer is non-null the object is alive."

**Follow-up.** When do you have to call a destructor yourself?

## Q2. Why is `sizeof(struct { char a; int b; })` often greater than 5?

**Strong answer.** The implementation inserts padding so `b` is aligned to `alignof(int)`, and it may pad the end so that arrays of the struct keep that alignment. The size and the padding are implementation-defined. I `static_assert` a size only when I also control the ABI, and I do not use a host struct as a wire image without checking `offsetof` and endianness.

**Weak signal.** "The compiler packs fields tightly unless you ask for padding."

**Follow-up.** What does `alignas` change, and what does a misaligned `uint32_t` load mean?

## Q3. Is this a defined way to read a `float`'s bits in C++17?

```cpp
float speed = 1.0f;
int bits = *reinterpret_cast<int*>(&speed);
```

**Strong answer.** No. It violates strict aliasing: an `int` lvalue is not allowed to access a `float` object. It can also be a strict-alignment problem if the types differed in alignment, though `float` and `int` often share alignment. The defined C++17 approach is `memcpy` into an `uint32_t`. C++20 adds `std::bit_cast`. I do not "fix" this by compiling with `-fno-strict-aliasing` unless I am maintaining C code that already depends on that flag and the build states it.

**Weak signal.** "It works on GCC with no warning, so it is defined."

**Follow-up.** Which pointer types are allowed to alias any object?

## Q4. A function returns `std::string` by value. The caller writes `const std::string& name = make();` and uses `name` for the rest of the block. Is that defined?

**Strong answer.** Yes. The temporary return value is bound to the local reference and its lifetime is extended to the lifetime of `name`. That is different from returning `const std::string&` from `make` to a local string inside `make`, which dangles. It is also different from a class member `const std::string&` bound to a temporary in the constructor: that temporary dies when the constructor finishes.

**Weak signal.** "Any const reference extends lifetime, including members and return values."

**Follow-up.** Does `std::string_view name = make();` extend the temporary `string`?

## Q5. You are reviewing a pool that placement-news a `Session` into a byte buffer and, on free, marks the slot empty without calling the destructor. `Session` holds a `vector`. What do you require?

**Strong answer.** The pool must call `session->~Session()` before reusing or releasing the storage. Otherwise the `vector`'s buffer leaks and the lifetime has not ended. The storage must be aligned to `alignof(Session)` and be at least `sizeof(Session)`. The pointer from placement new is not passed to `delete`. The empty state of the slot must not be read as a `Session`. I want a test that constructs, destroys, and constructs again in the same bytes.

**Weak signal.** "The buffer going out of scope frees everything inside Session." It frees the bytes of the `Session` object, not the heap buffer the `vector` owns.

**Follow-up.** What changes if `Session` is trivially destructible?

## Q6. A DMA descriptor struct is trivially copyable, standard-layout, and `static_assert`ed to 16 bytes with explicit `offsetof` checks. Is `memcpy` onto the wire enough?

**Strong answer.** It is enough for a host with the same endianness and the same layout the device expects, and the asserts are the right review. It is not enough if the device is big-endian and the host is little-endian, or if a future compiler flag changes packing. I treat the asserts as the ABI test and I still name endianness in the comment or I encode fields with shifts. Trivial copyability is what makes the `memcpy` defined. It does not make the protocol correct.

**Weak signal.** "Trivially copyable means the struct is the wire format."

**Follow-up.** Why is a `std::string` member an immediate rejection in that struct?
