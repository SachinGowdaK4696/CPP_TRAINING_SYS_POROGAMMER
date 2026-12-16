# C++ system programmer course

A C++17 course for a Linux and C++ system-programmer lead. Each core topic is a short lesson, a few programs that build and run, three exercises, and an interview checkpoint. T37 (AUTOSAR) and T38 (ROS 2) are outlines. The capstone is a bounded CAN frame pipeline you can build on this machine.

No board, AUTOSAR stack, or ROS graph is required. Embedded, RTOS, and CAN topics run here through register mocks, a priority simulator, and a software codec.

## Build

You need CMake 3.16 or newer, a C++17 compiler (GCC or Clang), and pthreads. Google Test is used by T40 and the capstone. CMake uses a system install if it finds one, and otherwise downloads Google Test 1.14.0.

```bash
cmake -S . -B build -DCPPTRAINING_SANITIZERS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
./build/capstone_can_pipeline
```

Turn sanitizers on when you run examples. A clean run is not a proof that the program is free of data races or of every undefined behavior. ThreadSanitizer is a separate build (`-fsanitize=thread`) and cannot be combined with AddressSanitizer. The course option enables AddressSanitizer and UndefinedBehaviorSanitizer together.

Targets are named `T01_examples_types_control_flow`: topic, then `examples` or `solutions`, then the file name. Run one from `build/` after compiling.

## How to study

Follow [docs/syllabus.md](docs/syllabus.md) from T01 upward. For a topic:

1. Read `README.md` and run the examples.
2. Do the three exercises before opening `solutions/`.
3. Answer `interview.md` out loud. Compare with the strong answer, then take the follow-up seriously.

[docs/lead-interview-map.md](docs/lead-interview-map.md) is a single mock loop across the topics a lead interview actually spends time on. [docs/seven-day-plan.md](docs/seven-day-plan.md) is a one-week pass over processes, memory, sockets, and debugging. [docs/interview-question-bank.md](docs/interview-question-bank.md) points each question at the topic that answers it.

## Language standard

Examples are C++17 with extensions off. Where C++20 or C++23 changes the rule (for example `std::span`, ranges, or `std::jthread`), the lesson says so. Parallel algorithms are described in T16 and are not linked, because `std::execution::par` needs a separate backend such as TBB.

## Layout

- `topics/T01_...` through `T36`, then `T39` through `T41`, and `T43` through `T50`: full topic packs
- `topics/T37_autosar_ecu_architecture` and `topics/T38_robotics_ros2`: outlines only
- `capstone/can_pipeline`: T42, the review exercise
- `docs/topic-template.md`: the shape every topic follows
