# T46 Solutions

## 1. Trace

The parent must see 42. The child's store to `value` is sequenced before the release store of `ready`. The parent's acquire load of 1 synchronizes with that release, so the write to `value` happens-before the parent's read. Seeing 0 after the acquire succeeds would be a bug in the protocol, not a permitted reordering.

## 2. Fix the code

See [wait_for_publish.cpp](wait_for_publish.cpp). The acquire load is the gate. The function does not touch the payload until that load observes the published flag.

## 3. System question

It is unsafe to treat the slot as published and to call `pthread_mutex_consistent` without looking. The index may not have moved, or it may have moved without a finished payload. A sequence number that the producer stores last, with a release, lets the consumer reject a slot whose sequence does not match the index it just observed. If the sequence is missing, the safe policy is to drop the segment and reinitialize, not to deliver the torn bytes.
