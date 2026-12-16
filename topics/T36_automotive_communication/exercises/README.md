# T36 Exercises

## 1. Trace

`encode_speed(12345, 4)` stores the raw speed little-endian in bytes 0 and 1, the counter in byte 6, and a CRC-8 of the first seven bytes in byte 7. What physical speed does a scale of `0.01` produce? What does `decode_speed` return if DLC is 4?

## 2. Fix the code

Build a UDS `0x22` request for DID `0xF190` as three bytes: service, DID high, DID low. Decode a positive response `62 F1 90 0A` and a negative response `7F 22 31`. The positive path reports the DID and payload `0x0A`. The negative path is not positive and the response code is `0x31`.

```cpp
bool ok = response[0] == 0x22;
```

The draft treats the request service as the success marker. A positive response is `0x62`. A compiling solution is `../solutions/uds_read.cpp`.

## 3. System question

Two ECUs exchange the wheel-speed frame. The receiver checks the CRC and not the counter. A gateway replays the last good frame while the sender is silent. What does the receiver accept, and what state should the speed signal enter if the counter does not advance within the timeout?
