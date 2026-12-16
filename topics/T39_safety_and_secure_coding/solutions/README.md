# T39 Solutions

## 1. Trace

The failure path returns before the addition. `INT_MAX + 1` is not evaluated, so the signed overflow does not happen. `checked_add(20, 22, sum)` stores 42 and returns true. `examples/checked_add.cpp` checks both.

## 2. Fix the code

See [reject_bad_index.cpp](reject_bad_index.cpp). The function rejects a null pointer and an index that is not less than `length` by returning `std::nullopt`. It indexes only after those checks. The three calls in `main` cover a hit, a high index, and a null base.

## 3. System question

The safety reviewer needs the watchdog's safety requirement to stay true: if the command can disable it, the hazard is no longer covered unless another mechanism takes over, and that mechanism is tested. "Factory only" is not a control if the command is still in the production image and reachable on the bus.

The cybersecurity reviewer needs the command treated as an attack path. Factory-only is a threat assumption, not a control, unless the production build removes it or the session is authenticated and authorized and the interface is not reachable in the field configuration. Both reviewers want a build or a lockout that is tested, not a comment. 26262 and 21434 are asking different questions about the same command. Neither is answered by trust in the procedure alone.
