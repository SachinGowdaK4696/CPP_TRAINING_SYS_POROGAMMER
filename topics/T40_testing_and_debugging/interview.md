# T40 Interview

## Q1. What does a failing `EXPECT_EQ` tell you that a green build does not?

**Strong answer.** It tells you this process ran this input and the value differed from the one the test names. A green build tells you the tests that exist passed. I want a test whose assertion would fail if the production check were deleted. I name the input in the test: the short frame, the full queue, the overflow. I do not treat "we ran it" as that test.

**Weak signal.** "If the tests pass, the function is correct."

**Follow-up.** When do you use `ASSERT` instead of `EXPECT`?

## Q2. What is a mock for, and what is a bad mock?

**Strong answer.** A mock replaces a collaborator so the test can force its behavior and count the calls. The sensor mock returns 3300 once, and the test checks that `scale_reading` divides by 10. A bad mock replaces the function under test, or it is so loose (`WillRepeatedly`) that a wrong number of calls still passes. I mock the edge: the device, the clock, the socket. I do not mock the decoder I am trying to pin down.

**Weak signal.** "Mocks make the test faster, so we mock everything."

**Follow-up.** What fails if `read` is not called?

## Q3. A sanitizer build is clean. What do you still not know?

**Strong answer.** I do not know about inputs we did not run, about data races unless this was a ThreadSanitizer build, or about paths the compiler deleted because of undefined behavior we did not execute. ASan and UBSan are strong evidence for the tests that ran. They are not a proof. I keep them in CI so the next bad frame fails in a test instead of in a vehicle. I do not disable one to get a green board without a written reason.

**Weak signal.** "Clean sanitizers mean there is no undefined behavior in the project."

**Follow-up.** Why are ASan and TSan separate builds?

## Q4. A field unit crashed and you have a core file. What do you do before you add logs and wait for the next crash?

**Strong answer.** I open the core with the matching unstripped binary: `gdb program core`, `bt`, and the registers or locals at the faulting frame. I check that the binary and the core are the same build. I look for the input still in memory if the frame buffer is there. I add a test that reproduces the fault if I can see the bytes. Logs are for the next time. The core is this time. JTAG is the same idea when the core never made it to a file because the board locked before the kernel could dump.

**Weak signal.** "Core dumps are obsolete. We only use traces."

**Follow-up.** What does `-O2` do to the `print` of a local that the compiler kept in a register?

## Q5. You are reviewing a coverage gate of 90% line coverage and no test for a bad DLC. What do you say?

**Strong answer.** The gate does not know which lines are the safety mechanism. I can reach 90% and never take the reject branch. I want a test that a short frame is rejected, and I use coverage to notice if that test is not actually compiled into the run. I do not add empty tests to paint lines. Fuzzing the decoder is how I look for lengths and CRCs I did not think of. Coverage tells me what the fuzzer or the tests have not touched yet.

**Weak signal.** "90% is the requirement, so the missing branch can be a follow-up."

**Follow-up.** What would a fuzzer harness for the decoder look like?

## Q6. How do you debug a failure that only happens with interrupts enabled and does not happen in the host test?

**Strong answer.** I keep the host test for the logic that does not need the device, and I use JTAG or a trace probe for the failure that needs the interrupt. I halt on the fault, not in a loop of prints that change the timing. I check the flag the ISR sets and the buffer index, and I look for the race the host test cannot schedule (T33, T34). I do not delete the host test because the board is "the real test". The board is where the integration fails. The host test is where the decoder stays honest.

**Weak signal.** "If it only fails on the board, the host tests are the wrong tool and we should stop writing them."

**Follow-up.** What symbol file does the probe need?
