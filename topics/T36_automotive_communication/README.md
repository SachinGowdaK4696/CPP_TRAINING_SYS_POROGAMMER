# T36 Automotive communication

## Outcome

You can build a classic CAN frame in software: an id, a DLC, and eight data bytes. You can place a little-endian signal, apply scale and offset, and check an end-to-end counter and CRC. You can recognize a UDS ReadDataByIdentifier request and a positive or negative response. You can say what SocketCAN is without requiring a CAN interface on this machine.

## Why it matters on a system

A vehicle signal is not a `float` on the wire. It is bits in a frame, in a named byte order, with a scale, and often with a counter and a CRC so a receiver can tell that a frame was lost or corrupted. The bugs are a host struct copied with `memcpy` (T03), a DLC that is shorter than the signal, and a counter that is not checked so a stale frame is accepted. A lead wants the layout in code that does not depend on the host endianness, and a reject path for a bad frame.

## The rule

**CAN** frames in the classic protocol carry up to 8 data bytes. The identifier is 11-bit or 29-bit. **CAN FD** raises the data length and the bit rate in the data phase. This topic's codec uses 8-byte classic frames so the arithmetic stays small. The length code is the DLC. A decoder that reads byte 7 when DLC is 4 reads off the payload. Reject that frame.

**Signals** are fields inside the payload. A little-endian `uint16_t` starting at byte 0 is `data[0] | (data[1] << 8)`, then the physical value is `raw * scale + offset`. The example scale is `0.01`, so raw `12345` is `123.45`. Do not cast the payload to a packed struct and hope the compiler's layout matches the database. A DBC file is the usual source of start bit, length, scale, and offset. This course uses one invented message, `0x123`, instead of a vendor database.

**End-to-end protection.** A counter in the payload changes every send. A receiver that sees a repeated or skipped counter counts a fault. A CRC over the protected bytes detects corruption. The example uses CRC-8 with polynomial `0x07` over the first seven bytes, stored in byte 7, and a counter in byte 6. A failed CRC rejects the frame. The counter is returned to the caller; a production receiver also compares it with the previous value modulo the counter width.

**UDS** (Unified Diagnostic Services) is a request/response protocol, often over CAN (ISO-TP carries multi-frame payloads; this exercise stays single-frame). Service `0x22` is ReadDataByIdentifier. The request is `22 DID_hi DID_lo`. A positive response uses the service id plus `0x40`, so `0x62`, and echoes the DID. A negative response is `7F` followed by the requested service and a negative response code. The solution decodes those two shapes and does not implement a diagnostic stack.

**SocketCAN** is Linux's CAN API: `PF_CAN` sockets and `struct can_frame`. Opening `can0` fails on a machine with no interface. The codec therefore does not open a socket. On Linux, when `<linux/can.h>` exists, the example copies a frame into a `can_frame` and checks the id, DLC, and first byte. That is the layout step. The `bind` and `write` belong in a program that has a real or virtual interface (`vcan0`). Do not fail the unit test because the laptop has no CAN controller.

**Ethernet, LIN, DoIP.** LIN is a simpler single-master bus. Automotive Ethernet and DoIP carry diagnostics over IP. They are different transports around the same habit: a defined byte layout, a length check, and a failure you can count. They are not implemented here.

## Pitfalls

- Trusting DLC from the wire and then indexing `data[dlc - 1]` without a range check.
- A CRC over the CRC byte itself, so the check can never match.
- Accepting a frame because the CRC matches and ignoring a stuck counter. The sender is repeating an old frame.
- `double` equality on a scaled signal. Compare a raw integer when you can, or use a range, as `main` does for `123.45`.
- SocketCAN `can_id` flags in the high bits (error, remote, extended). A plain 11-bit id and an extended id are not the same integer once those flags are set.

## In this folder

- `examples/can_codec.cpp` encodes and decodes wheel speed, rejects a short DLC, and optionally fills a `can_frame`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
