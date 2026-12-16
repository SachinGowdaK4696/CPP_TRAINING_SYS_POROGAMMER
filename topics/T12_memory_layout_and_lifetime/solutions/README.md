# T12 Solutions

## 1. Trace

`uint32_t` typically requires 4-byte alignment, so the compiler inserts 3 padding bytes after `id`. The struct may also gain trailing padding. `sizeof` is implementation-defined and is often 12. `std::is_trivially_copyable<Frame>::value` being true means the object representation may be copied with `memcpy`. That does not remove the padding from the copy.

## 2. Fix the code

See [aligned_placement.cpp](aligned_placement.cpp). The buffer is `alignas(Sample)` and `sizeof(Sample)` bytes. Placement new starts the lifetime. The explicit destructor ends it. There is no `delete`, because the storage is the array, not a heap allocation.

## 3. System question

`"adc0"` creates a temporary `std::string` bound to the constructor parameter. Binding that (or a temporary materialized for the parameter) to the reference member does not extend the temporary to the lifetime of `Driver`. The temporary is destroyed when the constructor exits. `name_` dangles. Any later use is undefined behavior.

Store `std::string name_` by value, initialized from the argument. The driver owns the characters. A `std::string_view` member is only acceptable when the API contract says the caller keeps the characters alive for the whole life of the driver, which a string literal does, and a temporary `std::string` does not. Value semantics are the review I would accept by default.
