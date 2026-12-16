# T09 Solutions

## 1. Trace

Destroying `a` is defined. A moved-from `std::string` is valid, and destruction has no extra precondition. `a.empty()` is not required to be true. The standard says the state is valid but unspecified. A particular library may leave it empty; a review may not depend on that unless the type's own contract says so. `std::vector`'s move does leave the source empty. `std::string` is not given that extra promise in the standard text that `vector` is.

## 2. Fix the code

See [return_by_value.cpp](return_by_value.cpp). `make_label` returns `std::string` by value and returns the local by name so NRVO or an implicit move can apply. The caller moves into `moved`, then assigns `"unused"` to `label`. The assignment is a use that the moved-from state allows. The program checks `moved`, not the unspecified in-between value of `label`.

`return std::move(label)` would also compile for a by-value return and would inhibit NRVO. The reference return in the exercise would dangle.

## 3. System question

`Buffer&&` as a member is an rvalue reference bound to an object, not an owner and not a forwarding reference. Binding it to a constructor parameter, or to a temporary, does not extend that object's life to match the driver. When the constructor returns, the reference dangles. The later read is undefined behavior.

The member that owns the bytes should be a `Buffer` by value, move-constructed from the parameter (`pending_(std::move(parameter))`), or a `std::unique_ptr<Buffer>` / `std::vector<std::uint8_t>` with the same transfer. The parameter itself should be `Buffer` by value or `Buffer&&` only for the duration of the constructor, and the member stores the object, not the reference.
