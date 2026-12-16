# T49 Kernel concepts and the dynamic loader

## Outcome

You can describe a system call, an interrupt, and an exception as three different entries into privileged code. You can say what the VFS and the page cache do for an application. You can explain why a shared library is built position-independent, and how `RPATH` / `RUNPATH` change the search `ld.so` performs.

## Why it matters on a system

A process that is slow on the second read of a file and fast on the third is often the page cache, not a cleverer parser. A binary that starts on a developer machine and fails with "library not found" in a container is a loader search path. A cgroup limit kills a process while `free` on the host still looks comfortable. A lead wants the privilege boundary and the deployment boundary named correctly.

## The rule

User mode and kernel mode are privilege levels. An application enters the kernel through a **system call**. The libc wrapper is not the syscall itself. `read` is a wrapper. `std::vector::push_back` is not.

An **interrupt** is an asynchronous event, typically from a device. An **exception** is synchronous with an instruction: a page fault, a breakpoint, a divide error. Device code in this course uses the exception path only as a fault (T43). It does not install interrupt handlers.

The **VFS** is the kernel's common file API. `open`, `read`, and `mmap` of a file go through it to a filesystem. The **page cache** holds file pages in RAM. A repeated read of the same file can be served from that cache and show up as a minor fault or as no fault at all, which is why a benchmark of `read` without dropping caches measures the cache. Kernel modules extend the kernel. Loading one requires privilege and a matching kernel. An application bug is not fixed by a module.

**Namespaces** give a process its own view of PIDs, mounts, networks, and users. **Cgroups** account for and limit CPU, memory, and I/O. A container is both. Memory pressure inside the pod is the cgroup's memory controller. Look there before you declare the host out of RAM (T43).

**Position-independent code** (PIC for libraries, PIE for executables) lets the loader map the object at an address chosen at run time, which is what ASLR requires. A shared library built without PIC is the historical exception, not what you ship.

The dynamic loader reads `DT_NEEDED` and maps those objects. Search order, simplified from `ld.so(8)`: `LD_LIBRARY_PATH` (ignored for setuid), then `DT_RPATH` if there is no `DT_RUNPATH`, then the cache and the default directories. If `DT_RUNPATH` is present, it is searched after `LD_LIBRARY_PATH` and `DT_RPATH` is ignored. `RUNPATH` of a binary does not, by itself, supply the search path for that binary's dependencies' dependencies the way a legacy `RPATH` can. Inspect with `readelf -d`. Use `ldd` only on binaries you trust: it may execute the file. `LD_DEBUG=libs` prints the search. Do not depend on `LD_LIBRARY_PATH` in a production unit. Put the path in the link, or install the library where the default search finds it.

`examples/executable_mapping.cpp` reads `/proc/self/maps` and prints the first mapping whose permission field is readable and executable. The permission field is the second column. The path can contain the letter `x` and still be a read-only mapping.

Static and shared libraries, mangling, and `extern "C"` are T29. This topic is the kernel boundary and the loader.

## Pitfalls

- Calling a libc function "a syscall" when it is pure user space (`strlen`) or when it may not enter the kernel (`gettimeofday` on a vDSO).
- Dropping the page cache in production to make a benchmark "fair".
- Shipping `LD_LIBRARY_PATH` in a systemd unit as the ABI strategy.
- Reading `r-xp` out of the pathname instead of the permission column.

## In this folder

Built only on Linux.

- `examples/executable_mapping.cpp` finds an executable mapping in `/proc/self/maps`.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
