# T34 Solutions

## 1. Trace

Without inheritance, Mid runs. High stays blocked behind Low, and Low cannot run while Mid is ready. That is priority inversion. With inheritance, Low's priority becomes High's for the hold, so Low runs and Mid does not. `examples/priority_inversion.cpp` checks those two outcomes. It does not call the kernel.

## 2. Fix the code

See [kick_watchdog.cpp](kick_watchdog.cpp). The limit is 2. Two ticks reach the limit and do not exceed it. `kick` returns the count to 0. Three more ticks exceed the limit and trip. A kick that is never called leaves the first two ticks in place, and the later ticks trip sooner and also hide whether `kick` works. The sequence in `main` uses the kick.

## 3. System question

Kick only after the control work that the watchdog is supposed to cover, not after the log. The log is a lower-priority job: copy a fixed-size fault record into a preallocated slot and let another task print it. If the slot is full, increment a drop counter and move on. The allocation, if it remains, is outside the deadline. The late sensor is a counted fault, not a reason to do unbounded work before the next kick. If the control work itself misses the period, the watchdog should be allowed to trip.
