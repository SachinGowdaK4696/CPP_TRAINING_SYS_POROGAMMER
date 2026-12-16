# T49 Interview

## Q1. What is a system call, and what is not?

**Strong answer.** A system call is the controlled entry from user mode into the kernel, through the architecture's syscall instruction, so the kernel can do something the process is not privileged to do itself. `read`, `mmap`, and `clone` have libc wrappers around that entry. `strlen` does not enter the kernel. A C++ library call may perform zero, one, or many system calls, and it may buffer. I look at `strace` when I need the real entries, not at the C++ signature.

**Weak signal.** "Every function in libc is a system call."

**Follow-up.** Why can a tight `gettimeofday` loop show almost no `strace` output on Linux?

## Q2. How does an interrupt differ from a page fault?

**Strong answer.** An interrupt is asynchronous. The CPU takes it because a device or another CPU signaled, not because this instruction faulted. A page fault is an exception tied to an instruction that touched memory the translation cannot accept. The kernel's page-fault handler may satisfy it (minor or major fault) or deliver SIGSEGV. I do not write an application "interrupt handler" for a page fault. I write correct accesses, and I use a signal handler only for the narrow async-signal-safe case in T35.

**Weak signal.** "A page fault is a hardware interrupt from the disk."

**Follow-up.** Which of the two can run while your thread is in the middle of an unrelated user-space instruction?

## Q3. What do the VFS and the page cache change about a "slow disk" report?

**Strong answer.** VFS is why `read` looks the same on two filesystems. The page cache is why the second read of a hot file may never reach the device. A profile that reads a file twice and concludes the code got faster has measured the cache. I ask whether the pages were already resident, and I look at major faults and the device's own counters before I rewrite the parser. Dropping caches is a lab technique. It is not a production fix.

**Weak signal.** "The VFS caches file data, so disk speed does not matter after the first boot."

**Follow-up.** What fault counter moves when the page cache must be read from the device?

## Q4. A shared library loads on your laptop and not in the container. What do you inspect?

**Strong answer.** I run `readelf -d` on the binary and on the library and compare `NEEDED`, `RPATH`, and `RUNPATH`. I do not start with `ldd` on an untrusted file, because `ldd` can run it. The loader search is `LD_LIBRARY_PATH`, then RPATH if RUNPATH is absent, then the cache and the default paths. RUNPATH is searched after `LD_LIBRARY_PATH` and does not automatically apply to nested dependencies. The container image is missing the library, or the path is a host path that the mount namespace does not contain. I install the library or I set a link-time RUNPATH. I do not paper over it with `LD_LIBRARY_PATH` in the unit file.

**Weak signal.** "`ldd` says not found, so I export `LD_LIBRARY_PATH` in the service."

**Follow-up.** Why is PIC required for that library to be mapped at an ASLR address?

## Q5. The host has free memory and the container is being OOM-killed. Where is the limit?

**Strong answer.** The cgroup memory controller is the limit the container sees. `free` on the host counts host pages, including cache the kernel can reclaim, and it does not know the pod's `memory.max`. I read the cgroup's current, max, and oom events, and the process's PSS inside that cgroup. Namespaces explain why the process's view of the machine is not the host's view. Raising the host's RAM does nothing if the cgroup max is unchanged. The application work is still to bound the cache (T43). The platform work is to set the limit on purpose.

**Weak signal.** "OOM means the machine is out of RAM. Add swap on the host."

**Follow-up.** What does a memory limit do to a process that only looks at `malloc` returning success?

## Q6. Two builds of the same tag disagree about which `libfoo.so` was loaded. What do you record so the next crash is attributable?

**Strong answer.** I record the compiler, the libstdc++ version, the link line, and the `DT_NEEDED` entries with their build ids. I keep the debug symbols matched to that build id (T41, T48). A RUNPATH that points at a developer directory is a defect in the release package. I also record whether the executable is PIE. When a crash core arrives, `gdb` needs that same set. "The source tag" is not enough if the loader picked up a different `libfoo.so` from `LD_LIBRARY_PATH` on one machine.

**Weak signal.** "The git tag matches, so the ABI matches."

**Follow-up.** What does `LD_DEBUG=libs` show that `readelf -d` cannot, and why is it still not the artifact you archive?
