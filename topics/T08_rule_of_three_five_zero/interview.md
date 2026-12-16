# T08 Interview

## Q1. What does the Rule of Five tell you to write?

**Strong answer.** If a class manages a resource in any of the destructor, copy constructor, copy assignment, move constructor, or move assignment, I define or delete all five. A user-declared copy or destructor suppresses the implicit move, so a class that looks movable silently copies. I mark moves `noexcept` when they only shuffle pointers or descriptors.

**Weak signal.** "The Rule of Five means always write all five, even for a struct of ints."

**Follow-up.** What does the Rule of Zero say to do instead?

## Q2. Why does a compiler-generated copy of `int* data` corrupt a heap buffer?

**Strong answer.** The generated copy copies the pointer. Two objects believe they own the same `new[]` allocation. Both destructors call `delete[]`. That is a double free, which is undefined behavior. The copy must allocate its own array and copy the elements, or copying must be deleted and ownership moved.

**Weak signal.** "The copy is shallow, which is faster, so it is the right default if I only delete in one destructor." You cannot pick which destructor runs last unless you add a shared owner.

**Follow-up.** What standard type already implements the deep copy you would otherwise write?

## Q3. How does copy-and-swap make self-assignment safe?

**Strong answer.** Assignment takes the right-hand side by value. Self-assignment copies `*this` into the parameter first, then swaps pointers with that copy, then the parameter's destructor frees the old array. I never delete the buffer I am still reading. If allocation throws while building the parameter, `swap` has not run and the left-hand side is unchanged. That is the strong guarantee for this assignment.

**Weak signal.** "I check `if (this != &other)` and that is the whole safety story" on an implementation that deletes `data_` before allocating. The check covers self-assignment and misses the exception path.

**Follow-up.** Where does the copy happen relative to the function being `noexcept`?

## Q4. A colleague adds `~Session() { log("bye"); }` to a class that holds `std::vector` and `std::string` and used to be moved into a container. What changed?

**Strong answer.** Declaring the destructor suppresses implicit move construction and move assignment. The class still compiles because the copy members are generated, and `vector` reallocation will copy instead of move. Logging in the destructor also runs on every temporary. I would not declare a destructor only to log. If I must, I default the move operations explicitly and decide whether they are `noexcept`. The Rule of Zero was the better fit.

**Weak signal.** "The destructor does not affect move. The compiler still generates everything."

**Follow-up.** Why does `vector` care that move is `noexcept`?

## Q5. You are reviewing a socket class with a custom destructor that closes an fd, a deleted copy constructor, and no mention of assignment or move. What do you write?

**Strong answer.** The deleted copy constructor suppresses the copy assignment and the implicit moves are not generated once a destructor or copy constructor is user-declared. I want the full set written down: copies deleted, move constructor and move assignment defined so the source fd becomes `-1`, and the destructor closes only a non-negative fd. Leaving them implicit is how a later maintainer adds a defaulted copy and double-closes. The class should not be assignable in a half-defined way.

**Weak signal.** "Deleted copy is enough; the rest defaults to safe."

**Follow-up.** Can you put this type in a `std::vector` if move is deleted too?

## Q6. When is a shallow copy the correct review decision?

**Strong answer.** When the pointer does not own. A non-owning observer copied into another observer is still a borrow, and the lifetime comment has to be true for both. Shared ownership is the other case, and then the copy increments a count in a control block rather than copying a bare pointer. I reject a shallow copy of `new`, of a file descriptor, or of a mutex. I ask "who frees this?" and if the answer is "both", the type is wrong.

**Weak signal.** "Shallow copy is always a bug."

**Follow-up.** How does `shared_ptr`'s copy differ from copying a raw pointer?
