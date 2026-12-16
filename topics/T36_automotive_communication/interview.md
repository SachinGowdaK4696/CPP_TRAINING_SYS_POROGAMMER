# T36 Interview

## Q1. Why is a scaled CAN signal not a host `float` stored at byte 0?

**Strong answer.** The database names a start bit, a bit length, a byte order, a scale, and an offset. The raw field is an integer in that layout. The physical value is `raw * scale + offset` after the integer is extracted with shifts. Copying a `float` or a packed struct uses the host ABI and will disagree with the other ECU. I test a known raw value against a known physical value. I reject the frame before the shift if the DLC does not cover the field.

**Weak signal.** "Both sides are little-endian, so memcpy of the struct is the signal."

**Follow-up.** What extra check does a counter give you that a CRC does not?

## Q2. What is the difference between a positive UDS response and a negative one for service `0x22`?

**Strong answer.** A positive response to ReadDataByIdentifier uses service id `0x62` (`0x22 + 0x40`) and echoes the data identifier, then the data. A negative response starts with `0x7F`, echoes `0x22`, and then a negative response code. I do not treat "any reply" as success. I also do not pretend a 3-byte positive header is the whole diagnostic stack: multi-frame responses need a transport, and this topic only decodes a single frame.

**Weak signal.** "UDS responses are the request with the high bit set, like every protocol." The offset is `0x40`, not a high bit, and negatives use `0x7F`.

**Follow-up.** Why is a DLC check still required on a diagnostic frame?

## Q3. A receiver accepts a frame when the CRC matches and the counter is equal to the previous counter. What fault did it miss?

**Strong answer.** A repeated frame. The CRC of a replay is valid because the bytes did not change. The counter is how the receiver notices that this is not a new sample. A skip in the counter is a lost frame. The policy (hold the last value, count a fault, or go to a safe state) has to be explicit. Matching CRC plus a stuck counter is not a fresh signal.

**Weak signal.** "CRC is enough because a repeat would not be sent."

**Follow-up.** Where do you store the previous counter so two buses do not share it?

## Q4. What does the SocketCAN code in this topic deliberately not do?

**Strong answer.** It does not open a socket or require `can0`. It copies the portable frame into `struct can_frame` when the Linux header is present, so the layout is compiled, and the test still passes with no interface. A real send is `socket(PF_CAN, ...)`, `bind` to an interface index, and `write`. That belongs behind a configuration that names the interface, and a missing interface is an error code, not a failed unit test of the codec. Extended ids need the `CAN_EFF_FLAG` bit. I do not set it for this 11-bit example.

**Weak signal.** "SocketCAN is the codec. If the header is missing the signals cannot be tested."

**Follow-up.** What does a virtual `vcan` interface let you test that this process does not?

## Q5. You are reviewing a decoder that casts the data bytes to `const SpeedFrame*` where `SpeedFrame` is a packed struct. What do you replace it with?

**Strong answer.** Explicit shifts into integers of a known width, then scale. A packed struct is a compiler extension, the field order and endianness are still an ABI, and an unaligned or short DLC makes the cast a bad load. I want a test vector from the database: these eight bytes, this physical value, this CRC. I want a reject when DLC is short and when the CRC fails. The cast does not give me those checks.

**Weak signal.** "Packed structs are how every automotive stack does it, so the cast is the ABI."

**Follow-up.** How do you keep the scale test from depending on exact `double` equality?

## Q6. LIN, CAN FD, and DoIP are all on the same ECU. What stays the same in your review even though the bytes move differently?

**Strong answer.** A length that is checked before use, a defined endianness, a timeout, and a fault counter when the protection check fails. CAN FD changes the length and the CRC polynomial, not the need for those checks. LIN changes the schedule and the master/slave roles. DoIP moves UDS over IP and adds a connection lifetime. I do not copy one decoder onto the other. I do insist that each transport rejects a short or corrupt payload and that the signal database, not the host struct layout, is the source of the physical value. The application still needs a safe state when the counter stops moving.

**Weak signal.** "They are all buses, so one driver class with a virtual send is the design."

**Follow-up.** What does ISO-TP add that a single CAN frame cannot carry?
