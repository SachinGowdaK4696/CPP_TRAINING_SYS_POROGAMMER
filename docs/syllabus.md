# Syllabus

Levels follow the course map: foundation, then classes and memory, the standard library and generic programming, concurrency and design, domain work, then testing, build, and the capstone. T37 and T38 are optional outlines.

## Foundation

- [T01 Language fundamentals](../topics/T01_language_fundamentals/README.md) — types, operators, control flow, functions, arrays, enums, namespaces, scope, storage duration
- [T02 Pointers and references](../topics/T02_pointers_and_references/README.md) — arithmetic, const, references, nullptr, array decay, function pointers, dangling references
- [T03 Conversions and bit operations](../topics/T03_conversions_and_bit_operations/README.md) — promotions, signedness, overflow, casts, masks, fixed-width types, endianness
- [T04 Compilation fundamentals](../topics/T04_compilation_fundamentals/README.md) — headers, macros, declarations, definitions, linkage, ODR

## Classes, lifetime, and memory

- [T05 Classes and initialization](../topics/T05_classes_and_initialization/README.md)
- [T06 Inheritance and polymorphism](../topics/T06_inheritance_and_polymorphism/README.md)
- [T07 RAII](../topics/T07_raii/README.md) — owning and borrowed resources
- [T08 Rule of Three, Five, and Zero](../topics/T08_rule_of_three_five_zero/README.md)
- [T09 Move semantics and value categories](../topics/T09_move_semantics/README.md)
- [T10 Forwarding and type deduction](../topics/T10_forwarding_and_type_deduction/README.md)
- [T11 Smart pointers](../topics/T11_smart_pointers/README.md)
- [T12 Memory layout and object lifetime](../topics/T12_memory_layout_and_lifetime/README.md)
- [T13 Memory allocation strategies](../topics/T13_memory_allocation_strategies/README.md)

## STL and generic programming

- [T14 STL sequence containers](../topics/T14_stl_sequence_containers/README.md)
- [T15 STL associative containers](../topics/T15_stl_associative_containers/README.md)
- [T16 STL algorithms and iterators](../topics/T16_stl_algorithms_and_iterators/README.md)
- [T17 Lambdas and callable objects](../topics/T17_lambdas_and_callables/README.md)
- [T18 Modern syntax and initialization](../topics/T18_modern_syntax/README.md)
- [T19 Modern utility types](../topics/T19_modern_utility_types/README.md)
- [T20 Templates and specialization](../topics/T20_templates_and_specialization/README.md)
- [T21 Advanced generic programming](../topics/T21_advanced_generic_programming/README.md)
- [T22 Compile-time programming](../topics/T22_compile_time_programming/README.md)
- [T23 Static polymorphism and type erasure](../topics/T23_static_polymorphism_and_type_erasure/README.md)

## Errors, concurrency, and design

- [T24 Error handling and exception safety](../topics/T24_error_handling/README.md)
- [T25 Threads and synchronization](../topics/T25_threads_and_synchronization/README.md)
- [T26 Asynchronous programming](../topics/T26_asynchronous_programming/README.md)
- [T27 C++ memory model and atomics](../topics/T27_memory_model_and_atomics/README.md)
- [T28 Concurrent data structures](../topics/T28_concurrent_data_structures/README.md)
- [T29 Compiler, linker, and ABI](../topics/T29_compiler_linker_abi/README.md)
- [T30 Performance engineering](../topics/T30_performance_engineering/README.md)
- [T31 Software architecture and design](../topics/T31_software_architecture/README.md)
- [T32 Design patterns](../topics/T32_design_patterns/README.md)

## Domain

- [T33 Embedded hardware programming](../topics/T33_embedded_hardware/README.md)
- [T34 RTOS and real-time design](../topics/T34_rtos_and_realtime/README.md)
- [T35 Linux system programming](../topics/T35_linux_system_programming/README.md)
- [T36 Automotive communication](../topics/T36_automotive_communication/README.md)
- [T37 AUTOSAR and ECU architecture (outline)](../topics/T37_autosar_ecu_architecture/README.md)
- [T38 Robotics C++ and ROS 2 (outline)](../topics/T38_robotics_ros2/README.md)
- [T39 Safety and secure coding](../topics/T39_safety_and_secure_coding/README.md)

## Delivery

- [T40 Testing and debugging](../topics/T40_testing_and_debugging/README.md)
- [T41 Build and quality tooling](../topics/T41_build_and_quality_tooling/README.md)
- [T42 Capstone: bounded CAN pipeline](../capstone/can_pipeline/README.md)

## Linux application interview

These topics are the operating-system, networking, troubleshooting, and lead-design material from the Linux and C++ interview guide. Read them with T35, T40, and T48's command list. The schedule is [seven-day-plan.md](seven-day-plan.md). The question index is [interview-question-bank.md](interview-question-bank.md).

- [T43 Linux virtual memory](../topics/T43_linux_virtual_memory/README.md) — page faults, RSS/VSZ/PSS, `brk` and `mmap`, leak investigation
- [T44 Process lifecycle](../topics/T44_process_lifecycle/README.md) — `fork`, copy-on-write, `execve`, zombies, `dup`, `O_CLOEXEC`
- [T45 Robust I/O](../topics/T45_robust_io/README.md) — short reads and writes, `EINTR`, `EAGAIN`
- [T46 Local IPC](../topics/T46_local_ipc/README.md) — pipes, FIFOs, shared memory, message queues, Unix sockets
- [T47 TCP and scalable I/O](../topics/T47_tcp_and_scalable_io/README.md) — byte streams, `TIME_WAIT`, `CLOSE_WAIT`, `select` / `poll` / `epoll`
- [T48 Production troubleshooting](../topics/T48_production_troubleshooting/README.md) — gdb, strace, perf, core dumps, runbooks
- [T49 Kernel concepts and the loader](../topics/T49_kernel_concepts_and_loader/README.md) — syscalls, VFS, page cache, cgroups, PIC, `RPATH`
- [T50 Lead design and leadership](../topics/T50_lead_design_and_leadership/README.md) — logger, TCP service, shared memory, incidents, STAR
