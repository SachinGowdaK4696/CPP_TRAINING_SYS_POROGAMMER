# T33 Solutions

## 1. Trace

`volatile` means each read of `status` is a real access. The compiler may not reuse a value loaded in a previous call or hoist the load out of a loop it can see. That is why a ready bit works. It does not make the load atomic with respect to another core, and it does not publish other writes. Two cores need an atomic or a lock, plus the platform's barrier if the device is involved. `examples/mmio_mock.cpp` is a host object with the same qualifiers, not a peripheral.

## 2. Fix the code

See [volatile_status.cpp](volatile_status.cpp). The member is a reference to a `volatile std::uint32_t`, so every `ready()` reads the current register value and tests bit 0. The constructor does not copy the bits into an ordinary `uint32_t`.

## 3. System question

Both sides do a read-modify-write. `volatile` forces the accesses to exist. It does not make the read-modify-write atomic. The ISR can read the old value, the foreground can write a cleared bit 0, and the ISR can write its stale snapshot with bit 1 set and bit 0 restored, or the other way around. An event bit is lost. The same bug exists for a non-atomic increment.

A count of events should be an atomic (`fetch_add`) if the platform's atomic is legal in the ISR, or a single-producer index in a preallocated ring that the ISR only stores into with a width the core writes atomically. A `volatile` increment of a 32-bit word is a traditional single-core pattern only when the ISR and the foreground cannot interleave the read-modify-write, which means the foreground masks that interrupt for the update. I would rather see the mask or the atomic written down than a comment that says volatile is enough.
