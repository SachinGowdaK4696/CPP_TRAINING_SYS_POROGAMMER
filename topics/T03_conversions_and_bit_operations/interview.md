# T03 Interview

## Q1. What is the difference between unsigned wrap and signed overflow?

**Strong answer.** Unsigned arithmetic is defined modulo 2^width. A `uint16_t` sum that does not fit becomes `sum % 65536`. Signed overflow of `+`, `-`, `*`, and an out-of-range signed left shift is undefined behavior. The compiler may assume it never happens. I do not demonstrate it with a program I expect to wrap.

**Weak signal.** "Both wrap around in two's complement, so it is fine."

**Follow-up.** Why is `if (x + 1 < x)` a bad overflow check for signed `x`?

## Q2. What type is `uint8_t{0xFF} << 1` before you assign it?

**Strong answer.** `uint8_t` promotes to `int` on any platform where `int` can hold 0..255, which is the desktop and the usual 32-bit microcontroller ABI. The shift happens in `int`. Assigning to `uint8_t` then truncates to 8 bits. If I wanted an 8-bit modular shift I still have to mask, and I should remember the promotion so `<< 8` is not "shifting an 8-bit register".

**Weak signal.** "uint8_t math stays in 8 bits."

**Follow-up.** What is the type of `~uint8_t{0}`?

## Q3. This comparison surprises the author. Why?

```cpp
int count = -1;
std::size_t limit = 10;
if (count < limit) { /* they expect this */ }
```

**Strong answer.** `count` converts to `size_t` because the usual arithmetic conversions prefer the unsigned operand when its rank is at least that of `int` (and `size_t` is unsigned, typically 64-bit here). `-1` becomes `SIZE_MAX`, and the comparison is false. I compare in a signed type wide enough for both, or I refuse a negative count before comparing with a size.

**Weak signal.** "size_t is just an integer, the branch is taken."

**Follow-up.** Where do container `.size()` comparisons hit the same trap?

## Q4. A log line dumps a struct with `uint16_t speed` onto the socket with `send(&speed, 2)`. The other ECU disagrees. What do you ask?

**Strong answer.** I ask which endianness the protocol specifies, and I stop sending the host object representation. I encode with shifts into a byte array. I also ask about alignment and padding if they were sending the whole struct. Host endianness is implementation-defined; the protocol is a contract. The receiving side uses the matching shifts, not a cast of the buffer to `uint16_t*`, which can also break alignment and aliasing.

**Weak signal.** "We are little-endian, and so are they, so the cast is fine."

**Follow-up.** What else breaks if you `reinterpret_cast` the buffer to a struct type?

## Q5. You are reviewing a saturating add on `int16_t` sensor ticks. What implementation do you accept?

**Strong answer.** Promote both operands to `int32_t`, add, and clamp to the `int16_t` range if the sum is outside it. Do not add in `int16_t` and then try to detect the overflow. Unsigned saturation is the same idea in `uint32_t` with a clamp to 65535 for `uint16_t`. I want a test at the numeric limits, not only at small values.

**Weak signal.** "Use a try/catch around the add" (signed overflow does not throw) or a bare `static_cast<int16_t>(a + b)`.

**Follow-up.** When is saturation the wrong policy compared with an error return?

## Q6. A flags byte uses bit 7 as a signed "error" because the author wrote `flags << 24 >> 24` on a 32-bit `int` to sign-extend. What do you replace it with?

**Strong answer.** I do not rely on implementation-defined right shift of a negative value, and I do not use a shift of a signed temporary as a sign-extend idiom in review. If the protocol bit is a boolean, mask it: `(flags & 0x80) != 0`. If I truly need an arithmetic sign-extend of a bit-field, I isolate the unsigned field and apply an explicit formula, and I test both signs. Shifting a signed value into the sign bit and hoping is how the bug survives a compiler upgrade.

**Weak signal.** "Arithmetic shift is what the hardware does, so the C++ is defined."

**Follow-up.** Which operation's shift behavior is fully defined for every input value?
