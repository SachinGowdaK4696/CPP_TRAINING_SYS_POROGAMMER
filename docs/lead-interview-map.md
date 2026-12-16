# Lead interview map

A system-programmer loop rarely walks T01 through T42 in order. It samples a few failure modes and asks you to make a choice. Use this as a 45-minute mock. Answer out loud, then read the linked checkpoint, including the follow-up.

## 1. Ownership and lifetime (about 10 minutes)

Start with a function that returns a reference, a `unique_ptr` passed by value, and a `string_view` into a temporary.

- Who owns the resource after the call, and who is only borrowing it? [T07](../topics/T07_raii/interview.md), [T11](../topics/T11_smart_pointers/interview.md)
- What is a moved-from object allowed to do? [T09](../topics/T09_move_semantics/interview.md)
- When does the lifetime of a temporary end, and which reference extends it? [T02](../topics/T02_pointers_and_references/interview.md), [T12](../topics/T12_memory_layout_and_lifetime/interview.md)

The lead is listening for "valid but unspecified" instead of "empty", and for a refusal to return a reference to a local.

## 2. Undefined behavior on a small trace (about 8 minutes)

- Signed overflow versus unsigned wrap. [T03](../topics/T03_conversions_and_bit_operations/interview.md)
- A data race on a non-atomic `int`. [T27](../topics/T27_memory_model_and_atomics/interview.md)
- What `noexcept` and the strong guarantee change in a container operation. [T24](../topics/T24_error_handling/interview.md)

Say "undefined" when it is undefined. A sanitizer-clean run is not a counterexample.

## 3. Sharing data across threads (about 8 minutes)

- `lock_guard` versus `unique_lock`, and why `scoped_lock` exists. [T25](../topics/T25_threads_and_synchronization/interview.md)
- When a mutex queue is the right review comment, and when an SPSC ring is justified. [T28](../topics/T28_concurrent_data_structures/interview.md)
- What `memory_order_relaxed` does not give you. [T27](../topics/T27_memory_model_and_atomics/interview.md)

Prefer the mutex until you can name the single producer, the single consumer, and the bound.

## 4. Linux process and I/O (about 8 minutes)

- What a file descriptor is, and what `epoll` waits for. [T35](../topics/T35_linux_system_programming/interview.md)
- Which functions are async-signal-safe, and why `printf` in a signal handler is a defect. [T35](../topics/T35_linux_system_programming/interview.md)
- How `mmap` differs from `read` into a buffer you own. [T35](../topics/T35_linux_system_programming/interview.md)

## 5. Bounded work (about 8 minutes)

- Where the steady-state path allocates, and what a fixed pool changes. [T13](../topics/T13_memory_allocation_strategies/interview.md)
- Priority inversion: who runs while the high-priority task is blocked, and what inheritance changes. [T34](../topics/T34_rtos_and_realtime/interview.md)
- A CAN signal's scale, a bad DLC, and an end-to-end counter. [T36](../topics/T36_automotive_communication/interview.md)

Tie this to the capstone review in [can_pipeline](../capstone/can_pipeline/README.md).

## 6. API shape (about 5 minutes)

- PIMPL, NVI, and who is allowed to depend on what. [T31](../topics/T31_software_architecture/interview.md)
- Strategy versus a switch, and an object pool versus `new` on the hot path. [T32](../topics/T32_design_patterns/interview.md)

Close by reviewing your own capstone against that sheet: RAII join, counted overflow, tests for a bad frame, and one measurement.

## 7. Linux application depth (add when the loop is a Linux service role)

- RSS versus VSZ, and why `free` did not shrink the process. [T43](../topics/T43_linux_virtual_memory/interview.md)
- `fork`, copy-on-write, and which descriptors survive `exec`. [T44](../topics/T44_process_lifecycle/interview.md)
- A short `write`, `EINTR`, and `EAGAIN`. [T45](../topics/T45_robust_io/interview.md)
- CLOSE_WAIT versus TIME_WAIT, and what the epoll thread must not do. [T47](../topics/T47_tcp_and_scalable_io/interview.md)
- What you capture before a restart. [T48](../topics/T48_production_troubleshooting/interview.md), [T50](../topics/T50_lead_design_and_leadership/interview.md)

The full question list is [interview-question-bank.md](interview-question-bank.md).
