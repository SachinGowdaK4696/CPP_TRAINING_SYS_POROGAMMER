# T09 Interview

## Q1. What does `std::move` do?

**Strong answer.** It casts its argument to an rvalue reference. The cast is `static_cast<remove_reference_t<T>&&>`. No resources move inside `std::move`. Overload resolution may then pick a move constructor or move assignment. If the object is const, the cast is a const rvalue reference and the copy constructor is the usual match.

**Weak signal.** "std::move moves the object and leaves it null."

**Follow-up.** What is a moved-from `std::string` required to guarantee?

## Q2. Which value category is `std::move(name)` if `name` is an lvalue `std::string`?

**Strong answer.** It is an xvalue. It is a glvalue because it still designates the object `name`, and it is an rvalue because the type is an rvalue reference, so the object may be treated as expiring. It is not a prvalue. The prvalue is what you had on the right-hand side when `name` was created, or what a function returns by value before it materializes.

**Weak signal.** "It becomes a temporary, so it is a prvalue."

**Follow-up.** Is a function that returns `std::string` by value producing an xvalue or a prvalue at the call?

## Q3. Why is `return std::move(buffer);` the wrong ending for a function that built a local `Buffer buffer;`?

**Strong answer.** The language already treats a local automatic object in a `return` as a candidate for a move if elision does not happen, and as a candidate for NRVO if it does. Casting it yourself blocks NRVO. You pay a move that elision could have removed. Return the name. Use `std::move` when the object you are giving away is not the return object, for example a parameter you are done with, where elision was never available.

**Weak signal.** "You must std::move locals or they are copied."

**Follow-up.** Why does `return Immobile{7};` compile when move and copy are deleted?

## Q4. A function takes `std::string&` and the caller writes `take(std::move(label))`. What happens?

**Strong answer.** It does not compile. `std::move` produces an rvalue, and a non-const lvalue reference does not bind to it. If `take` should consume the string, it takes `std::string` by value (and moves from the parameter into storage) or it takes `std::string&&` and moves from that. If `take` should only read, it takes `const std::string&` or `std::string_view`, and the caller does not move.

**Weak signal.** "The move will bind to the reference and empty label."

**Follow-up.** What does a by-value parameter do with an lvalue argument versus an rvalue argument?

## Q5. You are reviewing code that, after `frame = std::move(incoming);`, still reads `incoming.sequence` to log the number it just queued. What is the defect?

**Strong answer.** Unless `Frame`'s move constructor documents that `sequence` is preserved, the read uses unspecified state. For a type you own, either document that move leaves the id intact and the buffer empty, or log `frame.sequence` after the move, from the object that owns it. I do not accept "it still prints the number on my compiler" as a contract. The source must remain destructible. That is the whole promise if you did not write a tighter one.

**Weak signal.** "Move only nulls pointers, so integers in the object stay. It is fine."

**Follow-up.** Which standard containers promise an empty source after move?

## Q6. A hot path copies a 1500-byte packet into a queue "because move is unsafe". What do you change, and what do you refuse to change?

**Strong answer.** I give `Packet` a `noexcept` move that transfers the buffer pointer or moves the `vector`, and the queue stores `Packet` by value and `push`es from an rvalue. I refuse to `std::move` out of an object another thread still reads, and I refuse to leave the producer using the packet after the push. Move is a transfer of ownership in one thread, not a synchronization tool. If the packet must stay with the producer, the queue stores a copy and the copy is the honest cost.

**Weak signal.** "Replace the copy with std::move everywhere the type matches and the data race goes away."

**Follow-up.** What extra requirement does `vector` reallocation put on that move?
