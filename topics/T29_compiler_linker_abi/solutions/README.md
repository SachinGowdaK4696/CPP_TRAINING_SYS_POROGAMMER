# T29 Solutions

## 1. Trace

`sensor->id()` runs `Rail::id` and returns 2. A typical compiler loads the vptr from the object and calls through the vtable slot for `id`. The standard requires the virtual call to use the dynamic type. It does not require a vtable or a particular object layout. `examples/virtual_and_c_linkage.cpp` is the call. `plain_id` is the unmangled C symbol next to it.

## 2. Fix the code

See [extern_c_boundary.cpp](extern_c_boundary.cpp). `extern "C"` fixes the language linkage of `read_status`. The symbol in the object file is `read_status`, not a mangled C++ name. The function still returns 3. Do not put a second `extern "C"` function with the same name in the program.

## 3. System question

`dynamic_cast` to a polymorphic type needs RTTI. A library built with `-fno-rtti` does not emit it, and a caller that expects it will fail at compile time or, across a mismatched boundary, at runtime. Virtual calls do not require RTTI. They still use the vtable.

Standardize the ABI flags in the build: exceptions, RTTI, the standard library, the architecture, and the calling convention. One toolchain file (T41) is the place. A shared library's public header should not force clients into `dynamic_cast` across the boundary. A virtual function or an explicit type tag is a stable operation. RTTI across an `.so` is a poor contract.
