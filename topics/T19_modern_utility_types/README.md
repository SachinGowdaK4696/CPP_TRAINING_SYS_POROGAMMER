# T19 Modern utility types

## Outcome

You can store a value that may be absent (`optional`), a value that is one of several types (`variant`), or a type-erased value (`any`). You can borrow characters with `string_view`, manipulate raw memory with `std::byte`, visit a variant, unpack a tuple with `std::apply`, and treat a `filesystem::path` as a path rather than as a string. You can convert numbers without undefined parsing.

## Why it matters on a system

Configuration, frame payloads, and file names show up as "maybe a value" and "one of these layouts". The defects are `optional` used without a check, `get` on the wrong variant alternative, a `string_view` into a temporary, and `any_cast` as a substitute for a closed set of types. A lead wants the closed set in the type when the set is closed.

## The rule

`std::optional<T>` is a value or nothing. `has_value()`, `operator bool`, and `value()` are the checks. `value()` throws `std::bad_optional_access` if empty. `value_or` supplies a fallback. `*opt` on an empty optional is undefined. Optional of a reference is not in C++17 (`optional<T&>` arrives later). A pointer is still the right borrow. Optional is for a value you own.

`std::variant<Ts...>` holds exactly one alternative. `std::get<T>` throws `std::bad_variant_access` on the wrong type. `std::get_if<T>` returns a pointer or null. `std::visit` applies a callable that must handle every alternative. `std::monostate` is the empty alternative when the first type is not default-constructible and you still need a default variant. Variant does not heap-allocate the alternatives; it is a discriminated union with a proper lifetime. It is not an open set of types.

`std::any` can hold any copyable type and remembers it. `any_cast<T>` throws on mismatch. `any_cast<T>(&any)` returns a pointer. Prefer `variant` when the alternatives are known. `any` belongs at a boundary with plugins or a loosely typed property bag, and it costs a heap allocation for larger objects.

`std::string_view` is a pointer and a length. It does not own and does not null-terminate guarantees beyond what the source had... it is not required to be null-terminated. Do not pass `view.data()` to a C API that expects a C string unless you know there is a terminator within the view. A view into a temporary `string` dangles. A view into a string literal is fine.

`std::byte` is a distinct byte type for raw memory. It does not participate in arithmetic. Shifts and bitwise operations are defined. Use it instead of `char` when the buffer is not text.

`std::tuple` and `std::apply` unpack a tuple into a function's arguments. `std::make_tuple` decays. `std::tie` binds references. Structured bindings (T18) cover the local-unpack case.

`std::filesystem::path` (C++17) stores a path, not a string you concatenate by hand. `filename()`, `parent_path()`, and `/` as the append operator handle separators. The path does not have to exist for those observers. `file_size` and `directory_iterator` do touch the filesystem and throw `filesystem_error` by default. This course's example only inspects a path value.

Numeric conversions: `std::stoi` throws on failure. `std::from_chars` (C++17) does not throw, does not allocate, and reports an error code. It is the parser for a hot path and for untrusted bytes. It does not handle locale.

```cpp
std::optional<int> parse_port(std::string_view text) {
  if (text == "ephemeral") {
    return std::nullopt;
  }
  return 8080;
}
```

## Pitfalls

- `optional<bool>` is a trap: a disengaged optional and `false` are different, and contextual conversions surprise people. Check `has_value()` when the value itself is bool.
- `visit` with a generic lambda that is not constrained must still compile for every alternative. `if constexpr` inside the lambda is the usual way.
- `string_view` constructed from a temporary `string` returned by `path.string()` dangles if you keep the view and drop the string. `path::filename()` returns a `path`, and `path` converts; keep the path or copy the string.
- `any` of a move-only type does not compile. Variant can hold a move-only type if you do not require a copy.
- `filesystem` operations are full of race windows with other processes. A path that existed at check time may be gone at open time. Open and handle the error. Do not TOCTOU a permissions check as a security boundary.

## In this folder

- `examples/optional_variant_view.cpp` returns `nullopt` or a port, holds a `variant`, and prints a `string_view` into a literal.
- `examples/filesystem_path.cpp` reads `filename` and `parent_path` without touching the disk.
- Exercises: [exercises/README.md](exercises/README.md).

Interview checkpoint: [interview.md](interview.md).
