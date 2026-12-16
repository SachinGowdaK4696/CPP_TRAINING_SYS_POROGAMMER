# T17 Solutions

## 1. Trace

`add(1)` returns `11`. The capture copied `10` at creation. The later assignment to `base` does not change the lambda. With `[&base]`, `add(1)` returns `101` as long as `base` is still alive at the call.

## 2. Fix the code

See [init_capture.cpp](init_capture.cpp). The init-capture move-constructs a `std::string` member from `name`. The lambda returns that member by copy, so the result is `"adc"`. The source is moved-from. On libstdc++ that string is empty, and the program checks `empty()` so a failed move is visible. The reference-capture version in the exercise would observe `clear()` and return an empty string, and it would dangle if it outlived `name`.

## 3. System question

The reference capture is valid only while the stack `Sample` is alive and still holds the reading the subscriber cares about. If the publisher reuses that object for the next reading before the subscriber runs, the callback observes the new reading or a torn one. If the subscriber queues work to another thread, it must own a copy (or a `shared_ptr` to an immutable sample) taken at the moment of the callback, not a reference to the publisher's scratch object.

`std::function` stores the callable, not the sample, unless the callable captured an owner. The list's copy of `std::function` copies the callable and therefore copies any by-value captures. A by-reference capture is copied as a reference. That distinction is the review.
