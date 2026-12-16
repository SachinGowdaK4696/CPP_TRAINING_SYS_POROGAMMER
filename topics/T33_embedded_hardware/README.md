# T33 Embedded hardware programming

## Outcome

You can talk to a device through a register map, and you can say what `volatile` does and what it does not do. You can describe a polled interrupt flag, why a DMA buffer needs a coherency story, and how `extern "C"` plus a startup sequence fit a cross-compiled image. The programs here run on the host against a mock register block. They do not flash a board.

## Why it matters on a system

A register is not a variable the compiler may keep in a register across a loop. The device changes it. A compiler that hoists the load will spin forever on a ready bit that it already "knows". The opposite bug is treating `volatile` as a lock, a memory barrier, or a way to publish data to another core. A lead wants those limits said out loud, and wants the access width to match the hardware.

## The rule

**MMIO.** Memory-mapped I/O is a region of addresses that are devices, not RAM. You model it as a struct of register-width integers and you qualify the members `volatile` so every read and write in the abstract machine happens. The access size must match the device. A `uint32_t` store is not two `uint16_t` stores. Do not take the address and pass it to a function that copies the struct with a normal assignment; that can tear and it can drop `volatile` if the destination is not volatile.

```cpp
struct Regs {
  volatile std::uint32_t control;
  volatile std::uint32_t status;
  volatile std::uint32_t data;
};
```

On a real target the struct is placed at the device address with a linker script (T29), often via an `extern` symbol or a `reinterpret_cast` from a documented integer address. That cast is outside the C++ object model. It is a hardware contract, isolated in one translation unit, not sprinkled through the program. This course's mock uses an ordinary object so the example runs under AddressSanitizer.

**`volatile` means** the compiler must emit the access. It does not mean atomic. A `volatile uint32_t` is not a synchronization edge between threads. It does not insert a memory barrier. It does not flush a cache. Two threads racing on a `volatile` object are still a data race if the accesses are not also atomic. ISRs on a single core are a special case the platform documents: a `volatile` flag set in the ISR and read in the foreground is the traditional pattern, and it is still not a license to share a non-atomic structure.

**Interrupts.** An ISR should do bounded work: set a flag or push an index into a preallocated ring, then return. It should not allocate, lock a mutex the foreground might hold, or call `printf`. The foreground polls or waits and does the real work. `examples/polled_flag.cpp` calls `isr_set` from `main`. That is a stand-in, not an interrupt controller.

**DMA and cache.** The CPU cache and a DMA engine can disagree about a buffer. After the CPU writes a buffer, the device may read stale RAM unless the platform cleaned the cache or the buffer is in a coherent region. After the device writes, the CPU may read stale cache unless the platform invalidated those lines. `std::atomic_thread_fence` orders CPU memory operations in the C++ model. It is not a cache-maintenance instruction. The HAL or the architecture manual names the operation (`dc civac`, a DMA sync API, a non-cacheable MPU attribute). The software sketch is: finish the bytes, then a release store on a flag the consumer acquires, and call the platform barrier the manual requires between those steps. Do not skip the manual because the host PC is coherent.

**C interoperability.** Startup code and vendor headers are often C. The boundary is `extern "C"` (T29). Do not throw across it.

**Startup.** Reset runs code that copies `.data` from flash to RAM, zeros `.bss`, runs C++ static constructors, then calls `main`. Depending on a global object's constructor to touch a device before `.bss` is cleared is a boot bug. Constructors that call other translation units' objects have the unspecified initialization order from T04.

**Cross-compilation.** The host `g++` does not produce firmware. A cross compiler is a different triplet:

```bash
aarch64-linux-gnu-g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -c device.cpp
```

The exact triplet, sysroot, and flags belong in the toolchain file (T41). This course does not require that compiler to be installed.

## Pitfalls

- A bit-field struct as a register map. Allocation order is implementation-defined. Use masks (T03).
- Reading a status register once into a non-volatile local and then looping on the local.
- `volatile` on the pointer (`uint32_t* volatile`) instead of the register (`volatile uint32_t*`). The first reloads the pointer. The second reloads the device.
- Clearing an interrupt flag with a read-modify-write that drops bits the device set between the read and the write.
- Allocating in an ISR because the host mock "worked".

## In this folder

- `examples/mmio_mock.cpp` writes control and data through a volatile register map and reads status.
- `examples/polled_flag.cpp` sets a flag from an ISR stand-in and lets the foreground take it.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
