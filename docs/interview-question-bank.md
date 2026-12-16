# Interview question bank

Each line is a question from the Linux and C++ lead guide. The link is the checkpoint that holds the strong answer. Answer out loud, then read the checkpoint, including the follow-up.

## Processes

- What happens in `fork`, including copy-on-write? [T44 Q1](../topics/T44_process_lifecycle/interview.md)
- How do `fork`, `execve`, and `waitpid` differ? [T44 Q2](../topics/T44_process_lifecycle/interview.md)
- What is a zombie, and what does it consume? [T44 Q3](../topics/T44_process_lifecycle/interview.md)
- What happens to file descriptors across `fork` and `exec`? [T44 Q4](../topics/T44_process_lifecycle/interview.md)
- Process states and a context switch. [T44 Q5](../topics/T44_process_lifecycle/interview.md), [T35](../topics/T35_linux_system_programming/interview.md)
- How do you write a signal handler safely? [T35 Q3](../topics/T35_linux_system_programming/interview.md)
- How does a process differ from a thread? [T25](../topics/T25_threads_and_synchronization/interview.md), [T44 Q6](../topics/T44_process_lifecycle/interview.md)

## Memory

- Virtual memory, page tables, and the TLB. [T43 Q1](../topics/T43_linux_virtual_memory/interview.md)
- Minor fault versus major fault. [T43 Q2](../topics/T43_linux_virtual_memory/interview.md)
- RSS, VSZ, and PSS. [T43 Q3](../topics/T43_linux_virtual_memory/interview.md)
- `malloc` versus `mmap`, and `new` versus `malloc`. [T43 Q4](../topics/T43_linux_virtual_memory/interview.md), [T13](../topics/T13_memory_allocation_strategies/README.md)
- Why `free` might not reduce RSS. [T43 Q4](../topics/T43_linux_virtual_memory/interview.md)
- How do you investigate a slow leak? [T43 Q5](../topics/T43_linux_virtual_memory/interview.md)
- What causes SIGSEGV, and how do you debug it? [T43 Q6](../topics/T43_linux_virtual_memory/interview.md)

## C++

- Does `std::move` move by itself? [T09](../topics/T09_move_semantics/interview.md)
- Lvalue and rvalue references, and forwarding. [T09](../topics/T09_move_semantics/interview.md), [T10](../topics/T10_forwarding_and_type_deduction/interview.md)
- Rule of Five versus Rule of Zero. [T08](../topics/T08_rule_of_three_five_zero/interview.md)
- When must a base destructor be virtual? [T06](../topics/T06_inheritance_and_polymorphism/interview.md)
- How does a `shared_ptr` cycle leak? [T11](../topics/T11_smart_pointers/interview.md)
- What invalidates `vector` iterators? [T14](../topics/T14_stl_sequence_containers/interview.md)
- What is undefined behavior? [T39](../topics/T39_safety_and_secure_coding/interview.md), [T03](../topics/T03_conversions_and_bit_operations/interview.md)
- How do exceptions interact with RAII? [T07](../topics/T07_raii/interview.md), [T24](../topics/T24_error_handling/interview.md)

## Concurrency

- What is a data race? [T27](../topics/T27_memory_model_and_atomics/interview.md)
- Mutex, semaphore, spinlock, and futex. [T25](../topics/T25_threads_and_synchronization/README.md)
- Why does a condition-variable wait need a predicate? [T25](../topics/T25_threads_and_synchronization/interview.md)
- Acquire/release publication. [T27](../topics/T27_memory_model_and_atomics/interview.md)
- False sharing. [T28](../topics/T28_concurrent_data_structures/interview.md)
- ABA. [T28 Q3](../topics/T28_concurrent_data_structures/interview.md)
- How do you prevent deadlock? [T25](../topics/T25_threads_and_synchronization/README.md), [T28](../topics/T28_concurrent_data_structures/README.md)
- A thread pool and its shutdown. [T26](../topics/T26_asynchronous_programming/interview.md), [T50 Q1](../topics/T50_lead_design_and_leadership/interview.md)

## IPC and networking

- Pipe, shared memory, or a Unix-domain socket. [T46 Q1](../topics/T46_local_ipc/interview.md)
- Synchronizing shared memory across processes. [T46 Q2](../topics/T46_local_ipc/interview.md)
- Why TCP does not keep message boundaries. [T47 Q1](../topics/T47_tcp_and_scalable_io/interview.md)
- TIME_WAIT and CLOSE_WAIT. [T47 Q2](../topics/T47_tcp_and_scalable_io/interview.md)
- Partial `send` / `recv`, `EINTR`, and `EAGAIN`. [T45](../topics/T45_robust_io/interview.md), [T47 Q3](../topics/T47_tcp_and_scalable_io/interview.md)
- `select`, `poll`, and `epoll`. [T47 Q4](../topics/T47_tcp_and_scalable_io/interview.md)
- A server for thousands of connections. [T47 Q5](../topics/T47_tcp_and_scalable_io/interview.md)

## Debugging and leadership

- 100% CPU. [T48 Q3](../topics/T48_production_troubleshooting/interview.md)
- A multithreaded hang. [T48 Q4](../topics/T48_production_troubleshooting/interview.md)
- A useful core dump. [T48 Q2](../topics/T48_production_troubleshooting/interview.md)
- File-descriptor exhaustion. [T48 Q6](../topics/T48_production_troubleshooting/interview.md), [T35](../topics/T35_linux_system_programming/interview.md)
- A release-only crash. [T48 Q6](../topics/T48_production_troubleshooting/interview.md)
- Running an incident. [T50 Q5](../topics/T50_lead_design_and_leadership/interview.md)
- Reviewing for correctness, performance, and operability. [T50](../topics/T50_lead_design_and_leadership/README.md)

The commands those answers assume are listed in [T48](../topics/T48_production_troubleshooting/README.md).

## Readiness

You are ready for a mock when you can do these without the page in front of you:

- Explain process creation, copy-on-write, descriptors, and signals.
- Explain virtual memory, faults, RSS, and PSS.
- Write a RAII wrapper and describe a moved-from object.
- Implement a bounded producer-consumer queue and its shutdown.
- Explain a data race, acquire/release, and deadlock.
- Explain a socket loop that handles a short write and `EAGAIN`.
- Name when you would reach for gdb, strace, perf, and a sanitizer.
- Design a service with an overload policy and a metric.
- Tell three stories from your own work: an incident, a measured improvement, and a disagreement or a mentoring moment.
