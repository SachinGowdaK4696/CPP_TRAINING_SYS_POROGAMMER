# T41 Solutions

## 1. Trace

The `static_assert` fails the compilation of that translation unit. C++14 is not the dialect this course claims. A passing probe does not mean warnings are on, sanitizers are on, or the linker script is the target's script. It only means this one file was compiled with a `__cplusplus` value of at least 201703. The flags live in `cmake/TrainingTargets.cmake`.

## 2. Fix the code

Configure from the repository root:

```bash
cmake -S . -B build
cmake --build build -j
```

The sanitizer job is a second build directory:

```bash
cmake -S . -B build-san -DCPPTRAINING_SANITIZERS=ON
cmake --build build-san -j
ctest --test-dir build-san --output-on-failure
```

`examples/standard_probe.cpp` is the target `T41_examples_standard_probe`. The bare `g++ topic.cpp` line is how a warning and a second standard sneak in.

## 3. System question

Open the linker map for the image you are about to flash, and the size of `.text` and `.rodata` before and after the logging change. The strings and the new calls should be visible. I refuse to "fix" it by deleting a safety check, shrinking a stack with no measurement, or turning off sections the startup code still copies. If the log strings are the cost, gate them out of the production image or cap the format buffer. If a library appeared in the map that the change did not intend to pull in, remove the link. Then rebuild and read the new map. Guessing from the source diff is how the wrong object stays in the image.
