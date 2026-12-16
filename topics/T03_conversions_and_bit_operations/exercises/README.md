# T03 Exercises

Do not write a program whose purpose is to overflow a signed integer.

## 1. Trace

Assume `int` is 32 bits. What is the type and the value of each expression?

- `std::uint8_t{200} + std::uint8_t{100}`
- `std::int16_t{-1} < std::uint16_t{1}`
- `(std::uint8_t{0x0F} | 0x80)`

## 2. Fix the code

The function adds two `uint16_t` sample counts and must not wrap: if the mathematical sum does not fit, store `65535` and return `false`. The first draft adds in `uint16_t` and compares the wrapped result with an operand, which reports the wrong failure mode once the sum modulo 65536 happens to look larger.

```cpp
bool saturating_add(std::uint16_t a, std::uint16_t b, std::uint16_t& out) {
  out = static_cast<std::uint16_t>(a + b);
  return out >= a;
}
```

`a + b` promotes to `int` if `int` is wider than 16 bits, so this particular expression often does not wrap at 16 bits at all; it wraps only if the sum exceeds `INT_MAX`, which two `uint16_t` values cannot. The comparison does not implement 16-bit saturation. Write the widen-then-clamp version. A compiling solution is `../solutions/saturating_add.cpp`. It must accept `1000+2000` and saturate `60000+60000`.

## 3. System question

A CAN helper copies a `struct { uint32_t id; uint16_t speed; uint8_t flags; }` into a frame with `memcpy`. Name three independent ways this can disagree with a specification that lists byte offsets, and say what you would put on the wire instead.
