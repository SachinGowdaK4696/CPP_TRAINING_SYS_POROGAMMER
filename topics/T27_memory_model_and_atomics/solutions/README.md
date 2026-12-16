# T27 Solutions

## 1. Trace

The payload write is sequenced before the release store. The acquire load that observes that store synchronizes with the release. The payload read is sequenced after the acquire. Happens-before follows, so the reader sees 42 and there is no data race on `payload`.

If both operations are `relaxed`, the flag update is still atomic, but it does not synchronize with the other thread. The write and the read of `payload` conflict and are not ordered. That is a data race. On x86 it may still print 42. That run is not a guarantee.

## 2. Fix the code

See [compare_exchange.cpp](compare_exchange.cpp). The first CAS expects 0, stores 1, and returns true. The second starts with `expected == 0` again, observes 1, fails, and writes 1 into `expected`. The failure order is `acquire`, not `acq_rel`. The atomic remains 1.

## 3. System question

The counter can stay `relaxed`. It does not publish the buffer and it does not need to.

The shutdown flag is a different atomic. A relaxed store after the free, and a relaxed load before another free, does not create happens-before. Both threads touching the buffer is a data race, and a double free is the symptom you happen to see.

The writer finishes every use of the buffer, then release-stores the flag. The reader acquire-loads the flag, and only after it observes the published value does it free the buffer. One owner frees it. The flag is the publication edge. The counter is not that edge, even if it lives on the next line.
