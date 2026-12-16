# T03 Conversions and bit operations

## Outcome

You can say which conversions are value-preserving, which are truncation, and which are undefined. You pack and unpack bit fields with unsigned masks, you use fixed-width types on a wire, and you encode multi-byte integers without assuming the host's endianness.

## Why it matters on a system

A status register, a CAN payload, and a protocol header are integers with positions in them. The bugs are signed overflow "that wrapped on my laptop", a right shift of a negative value, a `uint8_t` promoted back to `int` before a mask, and a `memcpy` of a `uint16_t` onto the wire that changes meaning when the board is big-endian. Leads ask you to name undefined versus modular arithmetic.

## The rule

**Integer promotions.** A type narrower than `int` (`uint8_t`, `int16_t` on a 32-bit `int`, `bool`) promotes to `int` if every value fits, otherwise to `unsigned int`. On a typical 32- or 64-bit target, `uint8_t` promotes to `int`, not to `unsigned`. Then the usual arithmetic conversions pick a common type. `uint8_t a = 0xFF; auto b = a << 8;` promotes `a` to `int` first, so the shift is an `int` shift. Assigning the result back to `uint8_t` truncates.

**Unsigned arithmetic** is defined modulo 2^n. `uint16_t` wrap is not undefined.

**Signed overflow** of signed addition, subtraction, multiplication, and left shift that cannot be represented is undefined behavior. It is not guaranteed wrap. Compilers may assume it does not happen and delete the check you wrote after the overflow.

**Right shift** of a negative signed value is implementation-defined. Do shifts on unsigned types.

**Casts.** `static_cast` is the explicit conversion you can explain. `reinterpret_cast` does not convert the value; it reinterprets the object representation and is easy to use as a strict-aliasing violation (T12). A C-style cast does whichever of those it needs and hides which one. Prefer `static_cast`.

**Endianness** is the order of bytes in a multi-byte object in memory. It is a property of the target, not of the C++ value. Wire formats name an order. Build that order with shifts and masks so the same source works on little- and big-endian hosts.

```cpp
void store_le_u16(std::uint8_t out[2], std::uint16_t value) {
  out[0] = static_cast<std::uint8_t>(value & 0xFFu);
  out[1] = static_cast<std::uint8_t>((value >> 8) & 0xFFu);
}
```

`uint16_t` is optional in theory and universal on the hosts this course cares about. Prefer `<cstdint>` over `unsigned short` when the width is part of the protocol. `int` stays the default for counts that are not on the wire; its width is implementation-defined and at least 16 bits.

## Pitfalls

- `if (a + 1 < a)` is not a portable signed overflow check. If overflow is undefined, the compiler may delete the test. Widen, use an unsigned type of known width, or check against `numeric_limits` before the operation.
- `~uint8_t{0}` promotes, inverts a signed `int`, and is not `0xFF`. Mask after the operation or start from `unsigned`.
- Mixing signed and unsigned in a comparison converts the signed operand to unsigned if the unsigned rank is greater or equal. `int i = -1; unsigned u = 1; if (i < u)` is false, because `-1` becomes a huge unsigned value.
- Bit-fields in structs have implementation-defined allocation and order. For a wire image, use explicit masks.
- `char` may be signed. A byte from a buffer stored in `char` can sign-extend when promoted. Use `uint8_t` or `std::byte` for raw memory.

## In this folder

- `examples/masks_and_width.cpp` packs ready/error/mode into one byte.
- `examples/endian_encode.cpp` writes a little-endian `uint16_t` and reports the host endianness. The wire bytes are fixed; the host label may be `little` or `big`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
