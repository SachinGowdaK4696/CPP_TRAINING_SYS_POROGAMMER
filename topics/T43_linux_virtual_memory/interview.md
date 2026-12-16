# T43 Interview

## Q1. What do page tables and the TLB do?

**Strong answer.** The page tables map a process's virtual pages to physical frames and permissions. The MMU consults them. The TLB caches translations so a later access to the same page does not walk the tables again. A TLB miss refills from the page tables. A page fault is the case where the walk itself cannot produce a valid translation or the access violates the permission. I do not call every TLB miss a fault, and I do not assume a fixed userspace layout across architectures because ASLR and the ABI move it.

**Weak signal.** "The TLB is RAM, and a page fault always means the program crashed."

**Follow-up.** Why can `malloc` return success before the new pages are in RSS?

## Q2. What is a minor fault, and what is a major fault?

**Strong answer.** A minor fault is fixed without storage I/O: first touch of an anonymous page, copy-on-write after `fork`, or a mapping whose page is already in memory. A major fault has to read the page from a file or from swap. Both are normal mechanisms of demand paging. SIGSEGV is the kernel refusing the access. I use the fault counters to see a working set being faulted in, and I use a segfault with a core or ASan to see an invalid access.

**Weak signal.** "Every page fault is a performance bug and should be zero in production."

**Follow-up.** Which of those faults does a copy-on-write page after `fork` produce when the child writes it?

## Q3. A monitor says VSZ is 8 GB and RSS is 200 MB. What do you tell the person who wants the process killed for using 8 GB?

**Strong answer.** VSZ is address space, including reservations that are not resident. RSS is what is actually in RAM for this process, and it double-counts pages shared with other processes. I would look at PSS before I called 200 MB "the cost", and I would check the cgroup limit before I blamed the host. An 8 GB virtual size with a 200 MB resident set is a reservation until something touches it or the allocator is holding a large arena. Killing on VSZ alone throws away that distinction.

**Weak signal.** "VSZ is the leak. RSS is only the cache."

**Follow-up.** Which `/proc` file has PSS, and why is it absent from `status`?

## Q4. The application calls `free` on a 1 KB block in a loop and RSS does not fall. Is `free` broken?

**Strong answer.** `free` returns the block to the allocator. A typical allocator keeps small blocks in an arena and does not `brk` downward or `munmap` for each of them. RSS stays high on purpose so the next `malloc` does not take a fault. A large allocation that went out through `mmap` can drop RSS when freed. I confirm which path with allocator stats or a heap profile, and I do not write a loop of `malloc`/`free` as a memory-returns-to-the-OS test.

**Weak signal.** "`free` always gives the pages back to the kernel. The kernel counters are lagging."

**Follow-up.** What does `std::vector::clear` do to `capacity`, and what does that mean for RSS?

## Q5. RSS climbs for six hours, then the cgroup kills the pod. How do you investigate?

**Strong answer.** I graph RSS, PSS, heap in use, queue depth, cache size, session count, and request rate on the same time base. I read `smaps_rollup` to separate anonymous heap from file mappings. I ask whether the climb is monotonic, per connection, or periodic. In a lab build I run ASan with LeakSanitizer, or a heap profile, and I look for a `shared_ptr` cycle, an unbounded cache, and a container that `clear`s without releasing capacity. I also check that the cgroup limit, not the host, is what fired. The fix needs a soak with a growth threshold, not one green unit test.

**Weak signal.** "Restart the pod on a timer so RSS never reaches the limit."

**Follow-up.** Why is a restart a mitigation and not a root cause?

## Q6. A release build dies with SIGSEGV and the debug build does not. What do you collect before you change code?

**Strong answer.** I keep the exact binary, its build id, and the core (`ulimit -c unlimited` or the systemd core path). I load them in gdb and take `thread apply all bt`. I treat the crash as possible undefined behavior that optimization was allowed to assume away: a lifetime error, a bad cast, a data race, an alignment mistake. ASan and UBSan on a replay are the next build, not a `printf` in the signal handler. The backtrace is where the fault was delivered. It may be downstream of the earlier corruption.

**Weak signal.** "Add a SIGSEGV handler that logs and resumes. The debug build is the real behavior."

**Follow-up.** Why is continuing after SIGSEGV unsafe even when the handler runs?
