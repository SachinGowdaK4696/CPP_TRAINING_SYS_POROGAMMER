# T41 Build and quality tooling

## Outcome

You can configure this course with CMake, name the warning flags, and say what a compiler, a linker, and a cross-toolchain each consume. You can inspect a binary with `nm` and a map file. You can describe a CI loop and the difference between a software-in-the-loop run and hardware-in-the-loop. The probe program in this folder only checks that the translation unit was compiled as C++17 or newer.

## Why it matters on a system

Most "it works on my machine" defects are the build: a different standard, warnings off, a host compiler pretending to be the cross compiler, or a CI job that does not run the tests. A lead wants one command that a new person can run, and a map file when the binary does not fit the board.

## The rule

**CMake** is the build entry for this repository. From the root:

```bash
cmake -S . -B build -DCPPTRAINING_SANITIZERS=ON
cmake --build build -j
ctest --test-dir build --output-on-failure
```

`CMAKE_CXX_STANDARD` is 17 and extensions are off. Targets get `-Wall -Wextra -Wpedantic` from `cmake/TrainingTargets.cmake`. Sanitizers are an option so a debug-and-check build is explicit. Do not add per-directory flags that drop a warning.

**Compilers.** GCC and Clang are both acceptable if they implement the same standard and the same sanitizer set you claim to run. The probe static-asserts `__cplusplus >= 201703L`. That macro is the standard the compiler claims, not a proof that the library headers match a different dialect.

**Cross-toolchains.** A toolchain file sets the compiler, the sysroot, and the flags for the board. The host build of this course is not that file. Firmware that only builds with the host `g++` is not firmware (T33).

**Git.** Small commits, no generated `build/` directory (it is gitignored), no secrets. A review looks at the diff of the decoder and the test together. A binary dropped into the repository is a review problem unless it is a fixture you can regenerate.

**CI.** The job configures, builds with warnings, runs tests, and fails the branch when any of those fail. A sanitizer job is a second configuration, not a replacement for the warning build. Caching the build tree is fine. Caching a green result without building is not.

**Binary inspection.** `nm -C`, `size`, and `readelf -S` answer "is the symbol there" and "how big is `.text`". A **linker map** (`-Wl,-Map=out.map`) lists where each symbol and section landed. You read it when a DMA buffer is in the wrong RAM or the image outgrew flash (T29). This course does not pass `-Map` by default, because the host link script is not the artifact. The flag is how you ask for the map on a target you care about.

**SIL and HIL.** Software-in-the-loop runs the decoder and the scheduler model on the host, which is what this repository does. Hardware-in-the-loop puts the real ECU, or a close image, against simulated sensors and a real bus. SIL does not catch a wrong register address. HIL does not replace the unit test that a bad DLC is rejected. Both are in the verification story. Neither is optional in a safety product, and this laptop only runs the SIL side.

## Pitfalls

- Treating a green IDE build with different flags as the CI build.
- `-Wno-error` or a blanket `-w` to get through a deadline.
- Committing `compile_commands.json` is harmless; committing object files is not. The gitignore covers the build directory.
- A map file from a different link than the binary you flashed.
- Calling a host test "HIL" because a GPIO was mocked in software.

## In this folder

- `examples/standard_probe.cpp` fails the compile if the compiler is not in C++17 mode.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
