# T39 Safety and secure coding

## Outcome

You can separate undefined behavior from implementation-defined behavior and from a checked failure. You can write a bounds check, a null check, and a signed add that does not overflow. You can say what MISRA C++:2023, AUTOSAR C++14, CERT, ISO 26262, and ISO/SAE 21434 each are for in a review, without quoting their text.

## Why it matters on a system

A safety case does not survive a data race, a signed overflow, or a buffer index taken from a frame without a check. Those are not "coding style". They are ways the program stops having a meaning the test can stand on. Cybersecurity review asks a related question: can an untrusted frame drive that index, that command, or that debug backdoor. A lead wants the check at the boundary and a named response when it fails, not a comment that the sender is trusted.

## The rule

**Undefined behavior** means the standard imposes no requirements. Signed overflow, data races, and out-of-bounds loads are in this set. The compiler may delete a check that would only be reached by overflow. **Implementation-defined** behavior is specified by the compiler: the width of `int`, the endianness of the host, the result of a right shift of a negative signed value. **Unspecified** behavior chooses one of a set of options, such as the order of evaluation of two function arguments. You may depend on implementation-defined behavior only when the toolchain documents it and the build pins that toolchain. You may not depend on undefined behavior because a test happened to pass.

**Defensive checks** belong on data that crossed a boundary: a length, an index, an enum from a byte, a pointer from another module. Check before use. On failure, return an error, count a fault, or enter the safe state. Do not continue as if the check were a log line. Do not "recover" from undefined behavior after it has already happened. The add in `examples/checked_add.cpp` refuses the operation before `left + right` would overflow.

```cpp
if (right > 0 && left > std::numeric_limits<int>::max() - right) {
  return false;
}
```

The subtraction `max - right` is safe when `right > 0`. The matching negative side is in the example. After the function returns false, `out` is unchanged.

**Rule catalogs.** MISRA C++:2023 and AUTOSAR C++14 are coding-rule sets used in automotive and other regulated C++. They restrict language features that commonly cause undefined behavior or unreviewable control flow (exceptions in some profiles, dynamic allocation after startup, and so on). This course does not reproduce their wording. CERT C/C++ is a public catalog of rules aimed at undefined behavior and security. Use them as a checklist with the project's deviation process. A deviation is a written reason, not a silent suppression of a warning.

**ISO 26262** is the functional-safety process for road vehicles: hazards, ASIL, requirements, design, verification, and evidence that the safety mechanism works. It is not a list of banned C++ tokens. A coding standard supports it by making faults of a certain class absent or detectable. **ISO/SAE 21434** is cybersecurity engineering for the vehicle lifecycle: assets, threats, and risk treatment. It shows up in review as "this interface is untrusted", "this diagnostic service is authenticated", and "this debug path is not in the production image". It is not the same document as 26262, and a safety mechanism that an attacker can turn off is both topics at once.

What a review in this course actually enforces:

- No undefined behavior on the path a test executes.
- Indexes and lengths checked against the buffer that will be used.
- No signed overflow used as a wrap.
- Resources bounded after startup on a real-time or safety path (T13, T34).
- Failures counted and visible, not swallowed.
- Warnings enabled, and a deviation written down if one is disabled.

## Pitfalls

- A sanitizer-clean run is not a certificate. It is one input on one toolchain.
- Disabling a warning globally because one line is noisy.
- Checking an index and then using a different, unchecked length.
- Treating "the bus is inside the vehicle" as trusted. A corrupted or replayed frame is still hostile to the decoder (T36).
- Copying a proprietary rule text into a source comment. Cite the rule id in the project's process, and write the local reason in your own words.

## In this folder

- `examples/checked_add.cpp` adds 20 and 22 and rejects `INT_MAX + 1` without performing that add.
- `examples/bounded_index.cpp` rejects nothing because index 2 is inside a three-element array, and it uses an `enum class` for the mode.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
