# T43 Solutions

## 1. Trace

`PROT_NONE` reserves virtual address space, so `VmSize` grows by about 1 GB plus mapping overhead. Nothing is resident until a store faults a page in, and a store to `PROT_NONE` faults as an error rather than as demand-zero. `VmRSS` stays near 500 kB. RSS is the RAM figure. VSZ is the reservation.

## 2. Fix the code

See [parse_rss.cpp](parse_rss.cpp). The key is matched at the start of a line, including the colon, and `strtol` parses the integer after that prefix. The first integer in the file is a different field.

## 3. System question

Check PSS and `Anonymous` against the cache's own size, and check whether erased nodes are still owned. A `shared_ptr` cycle, or a raw pointer that escaped into a list the timer does not see, keeps the allocation alive. The allocator is then correctly retaining reachable objects. `free` never saw them. Also check `capacity` on a `vector` that was `clear`ed: the objects are gone and the buffer remains. A heap profile attributes the bytes to the insert site. Agreeing that `free` is broken skips that distinction.
