# Seven-day plan

One pass for a Linux and C++ lead interview. Five or six hours a day. Each day ends with an explanation you can give out loud, without the notes.

The course is C++17. The same rules hold for a C++14 interview. Where a C++17 name appears, `std::scoped_lock` is the one to translate: on a strict C++14 codebase, lock several mutexes with `std::lock` and adopt them into `std::unique_lock`. `std::jthread` and `std::counting_semaphore` are C++20. Do not require them.

| Day | Study | Build and run | Say this when you stop |
| --- | --- | --- | --- |
| 1 | [T44](../topics/T44_process_lifecycle/README.md), [T43](../topics/T43_linux_virtual_memory/README.md), [T35](../topics/T35_linux_system_programming/README.md) | `fork_exec`, `cloexec_dup`, `proc_memory`, the T35 pipe | What `fork` copies, what a zombie holds, and why RSS and VSZ differ |
| 2 | [T07](../topics/T07_raii/README.md) through [T11](../topics/T11_smart_pointers/README.md), [T14](../topics/T14_stl_sequence_containers/README.md) | A RAII wrapper from T07, `vector_reserve`, `priority_queue` | Who owns the resource, and which iterators a `push_back` kills |
| 3 | [T25](../topics/T25_threads_and_synchronization/README.md), [T27](../topics/T27_memory_model_and_atomics/README.md), [T28](../topics/T28_concurrent_data_structures/README.md) | The condition-variable queue and the bounded drop queue | Why the wait has a predicate, and what a data race is |
| 4 | [T45](../topics/T45_robust_io/README.md), [T46](../topics/T46_local_ipc/README.md), [T47](../topics/T47_tcp_and_scalable_io/README.md) | `write_all_pipe`, `unix_socket`, `tcp_echo` | How a short `write` is finished, and what CLOSE_WAIT means |
| 5 | [T40](../topics/T40_testing_and_debugging/README.md), [T48](../topics/T48_production_troubleshooting/README.md) | The T40 tests, `count_fds` | The order of a CPU investigation and of a hang, before anyone restarts |
| 6 | [T29](../topics/T29_compiler_linker_abi/README.md), [T49](../topics/T49_kernel_concepts_and_loader/README.md), [T50](../topics/T50_lead_design_and_leadership/README.md), the [capstone](../capstone/can_pipeline/README.md) | `bounded_logger`, `capstone_can_pipeline` | A bounded logger and a service, including the drop policy |
| 7 | [interview-question-bank.md](interview-question-bank.md) and [lead-interview-map.md](lead-interview-map.md) | Answer twelve questions out loud | Three of your own stories: an incident, a measured speedup, a disagreement |

A strong answer names the mechanism, the failure path, and the trade-off. It includes what you would measure. A lock-free structure is not assumed to be faster than a mutex queue.
