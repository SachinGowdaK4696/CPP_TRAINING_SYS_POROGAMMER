# T43 Linux virtual memory

## Outcome

You can separate a virtual address from a physical page, and a minor fault from a major fault. You can read `VmSize`, `VmRSS`, and `Pss` and say why `free` often leaves RSS unchanged. You can investigate a slow leak without treating every page fault as a crash.

## Why it matters on a system

A service that "uses 4 GB" may have a large virtual reservation and a small resident set, or the opposite: a heap arena that keeps pages after `free`. The out-of-memory killer, or a cgroup limit, then looks like a random death. A lead wants the mapping, the resident set, and the allocator's policy named separately.

## The rule

Each process has a **virtual address space**. The MMU translates a virtual page to a physical frame through page tables. The **TLB** caches recent translations. A miss in the TLB is not, by itself, a fault. Layout of the executable, data, heap, shared libraries, `mmap` regions, and stacks depends on the architecture and on ASLR. The C++ standard does not define that picture.

A **page fault** is the CPU exception raised when the translation or the permission check cannot finish. The kernel then decides what it is:

- A **minor fault** is resolved without reading storage. Copy-on-write, a page already in the page cache, and a first touch of a zero page are minor faults.
- A **major fault** needs I/O, typically a file-backed page that is not resident.
- A fault on an unmapped address or a write to a read-only page with no copy-on-write excuse becomes **SIGSEGV**. Catching that signal and continuing as if the memory were valid is not a repair.

Demand paging means a fault can be the normal way a page becomes resident. `malloc` may return before the pages exist. The first store is the fault.

`malloc` / `operator new` ask the process heap (`brk` / `sbrk`) or an anonymous `mmap`, depending on the size and the allocator. glibc's threshold is implementation-defined and can be changed at run time. `free` of a small block usually returns the block to the arena. RSS stays up so the next `malloc` is cheap. `free` of a large `mmap` chunk may `munmap` and drop RSS. That is the allocator, not a C++ rule. `std::vector::clear` does not promise to return capacity to the OS. `shrink_to_fit` is a non-binding request.

**VmSize** (VSZ) is virtual address space. **VmRSS** (RSS) is the resident physical memory charged to the process. **PSS** splits each shared page across the processes that map it, so it is the fairer "what did we add" number. PSS is in `/proc/PID/smaps` or `smaps_rollup`, not in `status`. `pmap -x PID` is the same data in a table. `free -h` and `vmstat` are the host. A container can be out of memory while the host still looks fine, because the cgroup limit is the one that fired.

## Pitfalls

- Reading VSZ and calling it the leak. A large `mmap` with `PROT_NONE`, or a heap reservation, inflates VSZ before a single byte is resident.
- Expecting `free` or `delete` to move RSS on the next sample. Measure after the allocator is allowed to unmap, and compare with the arena still holding the cache.
- Summing RSS of every process and comparing it to physical RAM. Shared pages are counted once per process. PSS is the column that divides them.
- Treating a minor-fault counter as a bug. A startup that faults in its working set is doing what demand paging is for.

## In this folder

Built only on Linux.

- `examples/proc_memory.cpp` reads `VmSize` and `VmRSS`, touches 8 MiB, and reads them again. It also prints `Pss`. A sanitizer build reserves a huge shadow region, so `VmSize` is not the application's footprint in that build. The pass condition is that RSS did not fall. Read VSZ from a non-sanitizer run when you want the number a human expects.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).

Commands that belong with this topic: `cat /proc/<pid>/status`, `cat /proc/<pid>/smaps_rollup`, `pmap -x <pid>`, `free -h`, `vmstat 1`. On many kernels, `/proc/pressure/memory` shows pressure before the OOM killer runs.
