# T41 Interview

## Q1. What does this course's CMake actually turn on?

**Strong answer.** C++17, no compiler extensions, and `-Wall -Wextra -Wpedantic` on every training target. Sanitizers are opt-in with `-DCPPTRAINING_SANITIZERS=ON` and then both ASan and UBSan. Tests are on by default and use Google Test for T40 and the capstone. I can point at `CMakeLists.txt` and `cmake/TrainingTargets.cmake` instead of remembering a flag from a wiki. If a target adds its own compile options, I want to know why it is not using the helper.

**Weak signal.** "CMake is the compiler."

**Follow-up.** What does `CMAKE_CXX_EXTENSIONS OFF` change?

## Q2. Why is a cross compiler not the host `g++` with a different `-march`?

**Strong answer.** A cross toolchain is a compiler, a linker, and a sysroot for the target ABI. `-march` on the host compiler still links the host C library and still uses the host startup files. The firmware will not boot. The toolchain file pins the triplet, the sysroot, and the CPU flags so every developer and CI use the same ones. The host build remains the place for logic tests. I do not `#ifdef` the algorithm so the host build tests a different decoder than the board.

**Weak signal.** "We compile with g++ on Ubuntu and copy the binary to the board."

**Follow-up.** What does the sysroot contain that a bare compiler does not?

## Q3. A CI job compiles and does not run tests, and the badge is green. What is the job missing?

**Strong answer.** The tests, and a non-zero exit when they fail. A compile-only job misses the bad DLC, the full queue, and the sanitizer findings. I want configure, build with warnings treated as a failed step if we claim that policy, test, and a sanitizer configuration. I want the job to use the same CMake options a developer is told to use. A green badge on a job that does not build the capstone is not a signal about the capstone.

**Weak signal.** "The developer runs tests locally, so CI only needs to compile."

**Follow-up.** Where do you fail the branch on a warning?

## Q4. What question does a linker map answer that `nm` does not?

**Strong answer.** `nm` lists symbols. The map lists where the linker placed sections and which object contributed how many bytes, including the address. That is how I see a buffer in the wrong memory region or a library that pulled in an unexpected object. I generate it with `-Wl,-Map=out.map` on the link I am about to flash. A map from a different flag set is a different image. I still use `nm -C` when the question is only "is `plain_id` unmangled".

**Weak signal.** "The map is a prettier nm."

**Follow-up.** Which section should an uninitialized global land in?

## Q5. You are reviewing a pull request that adds a 2 MB fixture binary and turns warnings off for one directory. What do you ask for instead?

**Strong answer.** I ask for a generator or a small source fixture checked in as data the test can read, not an opaque binary nobody can diff. I ask for the warning to be fixed, or for a single line to carry a pragma and a comment that names the diagnostic and the reason. A directory-wide `-w` hides the next bug. The Git diff should show the test and the code together. Secrets and build products do not belong in the commit. `build/` is already ignored.

**Weak signal.** "Binaries are fine if Git LFS is on, and warnings are noisy."

**Follow-up.** What belongs in `.gitignore` for this repository?

## Q6. How do you explain SIL and HIL to someone who wants one test rig?

**Strong answer.** SIL runs the software on a host or a model: the decoder, the queue, the scheduler simulation. It is fast and it is where assertion tests live. HIL runs the integrated target against signals that look like the vehicle, often with real I/O. SIL will not catch a wrong pinmux. HIL will not cheaply run a thousand CRC mutants. I want both, and I want a defect found in HIL turned into a SIL test when the logic can be reproduced off the board. Calling the host tests HIL because a struct was named `Hardware` is the review comment.

**Weak signal.** "HIL is better, so we can drop the unit tests."

**Follow-up.** What does this course's capstone actually exercise?
