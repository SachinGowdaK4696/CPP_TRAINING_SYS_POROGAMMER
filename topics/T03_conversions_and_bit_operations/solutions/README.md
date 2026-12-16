# T03 Solutions

## 1. Trace

On a platform where `int` is 32 bits:

- `uint8_t + uint8_t` promotes both operands to `int`. The type is `int` and the value is `300`.
- `int16_t{-1}` promotes to `int`. `uint16_t{1}` converts to `int` as well if every `uint16_t` fits in `int`, which it does. The comparison is `int(-1) < int(1)`, which is true. This is not the `size_t` trap. The trap appears when the unsigned operand has rank greater than or equal to `int` and does not convert to `int`, for example `uint32_t` against `int` on a 32-bit `int`, or `size_t` against `int`.
- `uint8_t{0x0F}` promotes to `int` before `|`. `0x80` is an `int`. The result type is `int` and the value is `0x8F`.

## 2. Fix the code

See [saturating_add.cpp](saturating_add.cpp). Both operands are widened to `uint32_t` before the add, so the sum cannot wrap at 16 bits and cannot overflow a 32-bit unsigned integer (the maximum sum is `131070`). If that sum exceeds `65535`, the output is clamped and the function returns `false`.

The draft's `out >= a` check is the classic unsigned wrap test, but it never sees a 16-bit wrap here because the addition already happened in `int`.

## 3. System question

- **Endianness.** `uint32_t` and `uint16_t` are stored in host byte order. The spec's byte 0 may be the opposite end of the value.
- **Padding.** After `uint16_t speed` the compiler may insert a padding byte before a following member, or after `flags` to satisfy alignment of the struct. `memcpy` of `sizeof(struct)` copies padding, which is unspecified bytes.
- **Integer width and alignment.** `uint32_t` is a value type, not a packed wire image. A later reader who casts a misaligned frame buffer back to the struct type also steps into alignment and aliasing problems.

Put explicit bytes on the wire: shifts and masks into a `uint8_t` array at the offsets the spec lists, with the endianness the spec names. Do not send `sizeof` of a host struct as a protocol.
