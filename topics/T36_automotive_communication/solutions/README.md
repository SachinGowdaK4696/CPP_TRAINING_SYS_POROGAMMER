# T36 Solutions

## 1. Trace

Raw `12345` times `0.01` is `123.45`. `decode_speed` returns false when DLC is not 8, before it trusts the CRC or the scale. `examples/can_codec.cpp` checks the speed with a range so the test is not an exact binary compare of a `double`, and it rejects the short frame.

## 2. Fix the code

See [uds_read.cpp](uds_read.cpp). The request is `22 F1 90`. The positive decoder requires `0x62` and reads the DID and the following data byte. The negative decoder requires `0x7F` and service `0x22`, and it keeps `0x31` as the response code. Neither path accepts the request service id as a response.

## 3. System question

The receiver accepts the replay. The CRC still matches because the payload is the old good frame. The speed looks fresh and is not.

If the counter does not advance within the timeout, the signal is stale. The receiver should count a fault and enter the defined safe state: hold-last only if the timeout has not fired, or invalid / substitute value once it has. Continuing to publish the replayed speed as live is the defect. The timeout and the counter check are both required. The CRC does not see a perfect replay.
