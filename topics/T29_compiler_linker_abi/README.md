# T29 Compiler, linker, and ABI

## Outcome

You can explain name mangling, why `extern "C"` exists, and what a vtable and RTTI are for. You can inspect symbols with `nm` and `readelf`, and you can say what LTO and a calling convention change. You can read a linker-script fragment as "where sections go" without pretending you have written a full embedded link.

## Why it matters on a system

An undefined reference to a mangled name, a C library linked from C++ without `extern "C"`, and a struct whose layout changed between two shared libraries are ABI bugs. They show up at link time or, worse, as silent memory corruption after a library upgrade. A lead wants you to look at the symbol and the section, not to rebuild blindly.

## The rule

The **compiler** turns one translation unit into an object file: machine code, data, and a symbol table. The **linker** resolves symbols across object files and libraries and writes a binary or a shared object. A **static library** is an archive of objects. A **shared library** is linked at load time (or later, with `dlopen`).

**Name mangling** encodes the C++ signature in the symbol so overloads can coexist. `nm` shows the mangled form. `nm -C` demangles. C does not mangle. A C++ declaration of a C function needs `extern "C"` so the symbol matches the C object file. You cannot overload two `extern "C"` functions with the same name. The header that both languages include wraps the declarations:

```cpp
extern "C" int plain_id();
```

A **vtable** is the usual implementation of virtual calls: an object carries a pointer to a table of function addresses. The call loads that pointer and jumps indirectly. A non-virtual function is a direct call (unless it is through a function pointer you wrote). Deleting through a base without a virtual destructor is undefined (T06) because the destructor that runs is the base one, and the vtable story does not include the derived cleanup.

**RTTI** (run-time type information) supports `dynamic_cast` and `typeid`. It is data the compiler emits for polymorphic types. `-fno-rtti` removes it and breaks those operators. It does not remove vtables. Virtual calls still work without RTTI.

**Calling conventions** say which registers hold arguments and the return value, and who pops the stack. The System V AMD64 ABI is what this host uses. A mismatch (compiling one file with a different convention, or writing assembly that clobbers a callee-saved register) corrupts the caller. You do not need to memorize every register. You need to know that the convention is part of the ABI and that inline assembly is held to it.

**LTO** (link-time optimization) lets the compiler see across TUs at link time and inline or delete functions it could not see before. It changes code size and it can surface ODR mistakes that a normal link ignored. It does not change the language rules.

**Symbols.** `nm -C`, `objdump -d -C`, and `readelf -s` are the inspection tools. A `U` symbol is undefined. A `T` symbol is text (code) defined here. Weak symbols and COMDAT groups are how template instantiations and inline functions merge. Duplicate strong symbols fail the link. That is the ODR case the linker catches (T04).

**Linker scripts** place sections (`.text`, `.rodata`, `.data`, `.bss`) at addresses. Embedded firmware uses them to put a vector table at the start of flash and a DMA buffer in a specific RAM bank. A fragment:

```
SECTIONS {
  .text : { *(.text*) }
  .data : { *(.data*) }
  .bss : { *(.bss*) }
}
```

This course does not feed that script to the host linker. The host default script is correct for these programs. The fragment is the vocabulary.

Shared libraries are normally built position-independent so the dynamic loader can map them at whatever address ASLR chooses. `ldd` prints the `NEEDED` libraries it would load. `readelf -d` shows the same entries plus `RPATH` or `RUNPATH` without executing the file. Prefer `readelf` on a binary you do not trust: `ldd` may run it. The loader search, cgroups, and the page cache are T49.

## Pitfalls

- Reordering members, inserting a virtual function, or changing a calling convention breaks ABI even when the source still compiles against the new header. A shared library and its callers must be built against the same ABI.
- `extern "C"` on a function that throws is a bad boundary. C has no unwind. Catch inside the C++ function.
- Looking at a vtable in a debugger and then depending on its layout in your code ties you to one compiler. The standard does not require a vtable.
- Stripping symbols (`strip`, `-s`) makes field diagnosis harder. Keep a symbolized build for the lab and know that the release binary may not have them.
- LTO can inline a function you thought was a stable boundary and then a function-pointer comparison or a breakpoint "disappears". That is an optimization, not a language change.

## In this folder

- `examples/virtual_and_c_linkage.cpp` calls a virtual override and an `extern "C"` function. Inspect the built binary:

```bash
nm -C T29_examples_virtual_and_c_linkage | head
objdump -d -C T29_examples_virtual_and_c_linkage | head
```

You should see a mangled C++ symbol for `Rail::id` and an unmangled `plain_id`.

- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
