# Topic template

Every core topic uses the same files. T37 and T38 are outlines only: one `README.md`, no targets.

## README.md

1. **Outcome.** What you can explain and what you can write after the topic.
2. **Why it matters on a system.** The failure mode a lead has actually shipped or reviewed: a dangling owner, a data race, an unbounded queue, a torn register.
3. **The rule.** The defined behavior, with one short correct snippet. Say when a behavior is implementation-defined or undefined.
4. **Pitfalls.** The nearby mistakes, including undefined behavior. Do not put a program that executes undefined behavior into the default build.
5. **In this folder.** Which example to run, then the exercises. Try the exercises before opening `solutions/`.

Keep the prose tight. Code in `examples/` carries the detail the lesson only sketches.

## interview.md

Six questions:

- Q1–Q2 recall the rule
- Q3–Q4 apply it to a small piece of code or a design choice
- Q5–Q6 are lead questions: trade-off, review comment, or what you would measure

Each question has:

- **Strong answer.** The rule, the failure mode, and the choice you would make.
- **Weak signal.** The shortcut answer that sounds familiar and is wrong or incomplete.
- **Follow-up.** One question a lead would ask next.

## examples/

One to three programs. Each is a `main` that runs and exits. Warnings are `-Wall -Wextra -Wpedantic`. Sanitizer-clean when `CPPTRAINING_SANITIZERS` is on.

## exercises/README.md

1. Trace or explain. No new program required.
2. Write or fix code. The broken sample lives in the exercise text. It is not a build target.
3. A system question: lifetime, undefined behavior, bounded resources, or an API review.

## solutions/

- `README.md` answers exercises 1 and 3 in prose.
- A `.cpp` file is the compiling fix for exercise 2, registered in that topic's `CMakeLists.txt`.

## Build names

`add_training_example(T01 examples/types_control_flow.cpp)` creates the target `T01_examples_types_control_flow`. The kind (`examples` or `solutions`) comes from the directory name. Multi-file programs use `add_training_program`. Tests use `add_training_test` and are only T40 and the capstone.
