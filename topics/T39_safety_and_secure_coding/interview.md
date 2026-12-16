# T39 Interview

## Q1. What is the difference between undefined behavior and implementation-defined behavior?

**Strong answer.** Undefined behavior has no requirements. The program may appear to work, may be optimized into something else, or may trap. Signed overflow and data races are undefined. Implementation-defined behavior is a choice the implementation must document, such as the width of `int` or the endianness of the object representation. I may rely on the documented choice when the build pins the toolchain. I may not rely on undefined behavior because a unit test passed. Unspecified behavior, such as argument evaluation order, is a choice the implementation does not even have to document from the list the standard allows.

**Weak signal.** "Undefined means the compiler prints a warning."

**Follow-up.** Why can a compiler delete a branch that checks for signed overflow after the overflow?

## Q2. How do you add two `int` values that came from a frame without overflow?

**Strong answer.** I check before the add. If the right operand is positive, the left must be at most `INT_MAX - right`. If it is negative, the left must be at least `INT_MIN - right`, and that subtraction is arranged so it does not itself overflow. On failure I return an error and I do not write the sum. I do not add and then look at the sign. I do not use a wider type only in my head: I use a wider type in the code, such as `int64_t`, when the product or sum fits there, and I still range-check before narrowing back.

**Weak signal.** "Integers wrap, so I cast to unsigned and back."

**Follow-up.** What do you return to the caller when the check fails?

## Q3. An index arrives in a CAN byte and is used as `table[index]`. What do you require?

**Strong answer.** A check that `index < length` of that table, and a defined failure if it is not: a fault counter and no load. The length is the size of the object I index, not a second constant that can drift. A null base pointer is rejected before the index. `enum class` does not save me if I cast the byte to the enum and switch without a default that faults. The example's `in_range` is the check. The unsafe version is the exercise.

**Weak signal.** "The sender is another ECU we built, so the index is safe."

**Follow-up.** How does this relate to a DLC check?

## Q4. What is MISRA or AUTOSAR C++ for, compared with ISO 26262?

**Strong answer.** MISRA C++ and AUTOSAR C++14 are coding rules. They constrain the language so reviews have a shared ban list and a deviation process. ISO 26262 is the safety lifecycle: hazards, integrity levels, requirements, and evidence. A coding rule helps 26262 by removing classes of faults. It does not replace a hazard analysis or a test that the safety mechanism detects the fault. I do not recite rule text I do not have licensed. I say which fault the rule is trying to prevent, in my own words, and I point at the code.

**Weak signal.** "If it compiles under MISRA, the ECU is ASIL D."

**Follow-up.** What is a deviation, and what must it contain?

## Q5. How does ISO/SAE 21434 show up in a code review that is not a process audit?

**Strong answer.** As trust boundaries. Diagnostic services, debug shells, and update paths are attacked, not only "internal". I look for an unauthenticated command that moves an actuator, a backdoor left compiled in, a secret in the source tree, and a parser that trusts a length from the network. 21434 is the cybersecurity process around those choices. 26262 still applies if the same command can violate a safety goal. I do not treat a safety mechanism as present if a public diagnostic service can disable it without the control the threat analysis required.

**Weak signal.** "21434 means we run a static analyzer once."

**Follow-up.** What is the difference between that and a functional-safety requirement?

## Q6. A sanitizer build is clean and the team wants to close the safety review. What is still open?

**Strong answer.** The sanitizer saw the inputs we ran, on one toolchain, and it does not prove the absence of races or the worst-case path. I still want the coding-rule deviations written, the boundary checks tested with values that fail, the resource bound tested when the queue is full, and a trace from the hazard to the mechanism and the test. A clean ASan run is evidence about those tests. It is not the safety case. I also want the production flags known: if production turns off asserts, the check has to be a real branch, not `assert`.

**Weak signal.** "ASan and UBSan passing means there is no undefined behavior left in the program."

**Follow-up.** Where would you put a test that the full-queue path counts a drop instead of allocating?
