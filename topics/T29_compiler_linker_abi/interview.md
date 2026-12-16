# T29 Interview

## Q1. Why does a C++ call to a C function fail with an undefined reference to a mangled name?

**Strong answer.** The C++ compiler emitted a reference to the mangled form of the declaration it saw. The C object file defined the unmangled name. `extern "C"` on the declaration tells the C++ compiler to use C linkage for that symbol. The header included by the C++ file is the place for that declaration, usually wrapped so the C compiler does not see `extern "C"` as a problem... A shared header uses `#ifdef __cplusplus` around `extern "C"`. The signatures must match exactly because the linker will not type-check them.

**Weak signal.** "I should compile the C file as C++ so the names match."

**Follow-up.** Can you overload an `extern "C"` function?

## Q2. What is a vtable, and what does it not guarantee?

**Strong answer.** It is the common implementation of virtual dispatch: the object points at a table of function addresses, and a virtual call is an indirect call through that table. The standard requires the behavior of the virtual call, not the table. I do not hard-code a vtable layout or a pointer offset in source. A non-virtual call does not consult it. RTTI is separate data used by `dynamic_cast` and `typeid`. Turning RTTI off does not turn virtual calls into direct calls.

**Weak signal.** "The vtable is in the standard, so the first word of every object is the vptr."

**Follow-up.** Why is a missing virtual destructor an ABI and a lifetime bug at the same time?

## Q3. What do `nm -C` and `readelf -s` tell you that the compiler front end does not?

**Strong answer.** They show the symbols that actually landed in the object or the binary: defined, undefined, weak, and in which section. That is how I confirm an `extern "C"` symbol is unmangled, how I see that an inline function was emitted, and how I see that a library I thought I linked did not provide the symbol I need. The compiler's error is the language view. The symbol table is the ABI view. I use both when a link fails.

**Weak signal.** "nm is a disassembler." `objdump -d` and `readelf -s` have different jobs. `nm` lists symbols.

**Follow-up.** What does a `U` symbol mean?

## Q4. What does LTO change, and what does it not fix?

**Strong answer.** It gives the optimizer a view across translation units, so it can inline, delete unused functions, and propagate constants it could not see before. It can make a build slower and it can make a breakpoint or a function size change. It does not fix an ODR violation; it can make an ODR violation more visible or, in the worst case, pick one of two different inline bodies. It does not change the calling convention. I turn it on for a release measurement, and I keep a non-LTO debug build for the lab.

**Weak signal.** "LTO links C and C++ without extern C."

**Follow-up.** Why might a function you expected to see in `nm` disappear after LTO?

## Q5. You are reviewing a shared library that added a field in the middle of a public struct. What breaks for clients that are not recompiled?

**Strong answer.** The ABI. Offsets of later fields change, `sizeof` changes, and a client compiled against the old header reads and writes the wrong bytes. That is not a link error if the function symbols did not change. I add the field at the end only when I also version the library, or I stop exposing the struct and hide it behind functions or a PIMPL (T31). A version script or an SONAME bump is how the loader refuses the mismatch. Recompiling every client is the other honest option, and it has to be the plan, not an accident.

**Weak signal.** "Source compatibility means binary compatibility."

**Follow-up.** What does a calling-convention mismatch look like compared with this layout bug?

## Q6. A firmware link uses a script that puts `.text` in flash and `.bss` in RAM. A new DMA buffer shows up in `.bss` at an address the DMA engine cannot reach. What do you look at?

**Strong answer.** I look at the map file (`-Map`) and the script's section assignments. The buffer needs a section attribute or a named section that the script places in the DMA-capable RAM, with the alignment the engine requires. I do not "fix" it by making the buffer a huge stack array. I also check that the startup code zeros `.bss` and copies `.data` before `main`, because a buffer that is not in the region the startup handles is not initialized the way the C++ abstract machine promised. The script fragment in the lesson is the shape, not a script I would paste onto a board without the memory map.

**Weak signal.** "The linker puts globals in RAM automatically, so DMA can see them."

**Follow-up.** What is the difference between `.data` and `.bss`?
