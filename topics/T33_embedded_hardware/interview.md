# T33 Interview

## Q1. What does `volatile` require the compiler to do, and what does it not order?

**Strong answer.** It requires each abstract-machine read or write of that object to actually happen, in the order of volatile accesses to volatile objects. The compiler may not hoist a status-register read out of a loop or delete a store to a control register as a dead store. It does not make the access atomic, it does not create a happens-before edge with another thread, and it does not flush a cache or drain a write buffer. I still use atomics for threads. I use `volatile` for a device register or for a flag the platform documents as shared with an ISR.

**Weak signal.** "volatile is how you write lock-free code."

**Follow-up.** What is the difference between `volatile uint32_t*` and `uint32_t* volatile`?

## Q2. Why is a packed struct of bit-fields a bad register map?

**Strong answer.** The compiler chooses bit-field allocation and padding. The device has a fixed bit position in a fixed access width. I use a `volatile uint32_t` and explicit masks so bit 0 is bit 0 and the store is a 32-bit store. I `static_assert` offsets if I overlay a struct on a documented map, and I do not let the compiler invent a read-modify-write I did not write unless the device says that is the access. A mock on the host is not proof the access width matches the bus.

**Weak signal.** "Packed bit-fields match the datasheet because the picture looks the same."

**Follow-up.** What goes wrong with a read-modify-write of a status register that has write-1-to-clear bits?

## Q3. An ISR allocates a `std::vector` and locks a mutex the foreground also locks. What do you reject?

**Strong answer.** I reject both. Allocation is unbounded and the allocator may already be locked by the foreground, which deadlocks the core. The mutex has the same problem: the ISR preempts the owner and waits for a lock that cannot be released until the ISR returns. The ISR stores a byte or an index into storage that was allocated before the interrupt was enabled, or it sets a `volatile` or atomic flag. The foreground does the allocation and the real work. The mock in this topic calls the ISR function from `main` so it can run on the host. The budget is still the ISR budget.

**Weak signal.** "Interrupts are threads, so a mutex is the normal tool."

**Follow-up.** What startup step must finish before that preallocated buffer is used?

## Q4. The CPU wrote a DMA descriptor and the device transferred zeros. Where do you look?

**Strong answer.** I look at coherency first. The CPU may have written the cache while the device read RAM. The platform needs a clean of those lines, or a non-cacheable mapping, before the device is kicked. I also check that the descriptor is in the memory the device can address, that the alignment matches the engine, and that a compiler barrier or an atomic release is not being asked to do the cache maintenance. `atomic_thread_fence` orders CPU accesses in the C++ model. It is not `dc civac`. The HAL function that the manual names is the one I want to see called, with the buffer address and length.

**Weak signal.** "Add volatile to the buffer and the DMA engine will see it."

**Follow-up.** What is the matching bug after the device writes and the CPU reads?

## Q5. You are reviewing a C++ driver that throws if a device id is wrong, and the function is called from a C startup hook. What is the boundary?

**Strong answer.** The C hook has no C++ unwind. A throw across `extern "C"` is not a supported error report. The C++ function catches nothing by leaking the throw; it returns an error code, and the C side branches. The declaration is `extern "C"`. I also check that static constructors are not the thing that touches the device, because constructor order across translation units is unspecified and startup may not have finished copying `.data`. Hardware init belongs in an explicit function called from `main` after the runtime is up.

**Weak signal.** "extern C turns off exceptions, so the throw is ignored."

**Follow-up.** What does the cross compiler command have to match besides the language standard?

## Q6. A teammate compiles the firmware with the host `g++` because the source is "just C++17". What is missing?

**Strong answer.** The host compiler targets this machine's ABI and OS, not the board's instruction set, syscall surface, or linker script. A cross compiler with the right triplet and sysroot is the compiler. The host build is still useful for the logic that has no registers: the codec, the state machine, the tests. Those are the files this course runs. The register translation unit is compiled with the cross compiler in the real tree, and it is not `#ifdef`d into a different algorithm. The mock and the hardware backend implement the same operations. The flags (`-Wall -Wextra`, the standard, the FPU, the endianness) are in the toolchain file so the two builds do not drift by accident.

**Weak signal.** "C++17 is portable, so the binary is portable."

**Follow-up.** Which startup sections must the linker script and the crt0 agree on?
