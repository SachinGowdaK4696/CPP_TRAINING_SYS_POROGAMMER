# T24 Interview

## Q1. What runs when an exception leaves a function, and what must a destructor not do?

**Strong answer.** Stack unwinding destroys automatic objects in reverse order of construction, from the throw site out to a matching handler. A destructor that throws during that unwind calls `std::terminate`. Destructors release resources and do not throw. I catch by reference so I do not slice a derived exception. I do not use exceptions as a second return channel from code that is already `noexcept`.

**Weak signal.** "Exceptions are slow, so the stack is not unwound in release builds."

**Follow-up.** What happens if a `noexcept` function lets an exception escape?

## Q2. Name the basic, strong, and non-throwing guarantees.

**Strong answer.** Basic: invariants hold and nothing leaks, but the object may have a different value. Strong: the call succeeds or the state is unchanged. Non-throwing: the function does not throw, which `noexcept` both documents and enforces with `terminate`. `vector` reallocation wants a non-throwing move so it can offer the strong guarantee without copying. I name the guarantee on mutating APIs in review instead of assuming strong.

**Weak signal.** "Strong means it catches all exceptions internally."

**Follow-up.** Why does the copy-and-swap implementation of strong need a non-throwing swap?

## Q3. A function updates `count_` and then `buffer_` and the buffer allocation throws. The catch block logs and returns. What guarantee did you fail, and what is the fix?

**Strong answer.** If `count_` already includes the element that was not stored, the invariant is broken. That is worse than the basic guarantee. The fix is to allocate and fill a temporary, then swap or move it into place, or to update `count_` only after the buffer update commits. If this path must not throw, preallocate and return an error code when the fixed capacity is full instead of allocating.

**Weak signal.** "The catch block makes it exception safe."

**Follow-up.** What does `std::vector::push_back` offer if the move constructor throws?

## Q4. When do you return `std::error_code` instead of throwing?

**Strong answer.** When the layer is exception-free: embedded, a real-time loop, a destructor, or a C boundary. The code is `nodiscard`, success is the default value, and the caller branches on it. I use `std::errc` for portable failures and a custom category only when the domain needs its own codes. I do not throw `system_error` on that path "just this once". At the edge of a library that throws, I catch and translate once.

**Weak signal.** "error_code is an int. Zero means success and everyone remembers."

**Follow-up.** What is the difference between `error_code` and `system_error`?

## Q5. You are reviewing `noexcept` on a function that parses untrusted bytes and calls `std::stoi`. What do you write?

**Strong answer.** I remove `noexcept` or I remove `stoi`. `stoi` throws on bad input, and `noexcept` turns that into `terminate`, which takes down the process for a malformed frame. On an exception-free parser I use `std::from_chars` and an `error_code`. `noexcept` stays on the swap and the move that truly cannot throw. A wide `noexcept` is not a performance hint I accept without reading the callees.

**Weak signal.** "noexcept lets the compiler optimize and stoi will not throw if we validated earlier."

**Follow-up.** How does `vector` behave differently if this type's move is `noexcept`?

## Q6. A team bans exceptions with `-fno-exceptions` and still links a library that throws on a bad configuration file. What is the failure mode, and what boundary do you want?

**Strong answer.** With exceptions disabled, a throw is not a defined unwind into a `catch`. The usual implementation calls `abort` or fails to link the throw. The configuration loader must not throw across that boundary. I want the library confined to a build that allows exceptions, translating to `error_code` before returning into the exception-free image, or I want a different parser. I also check that `new` failure is handled, because a throwing `new` is another hidden throw. The ban is a build mode, not a proof the transitive includes obey it.

**Weak signal.** "fno-exceptions ignores throw statements, so the library is safe."

**Follow-up.** Where would you still allow an exception inside an otherwise exception-free process?
