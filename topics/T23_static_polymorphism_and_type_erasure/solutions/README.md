# T23 Solutions

## 1. Trace

The call is not virtual. `read` is an ordinary function that casts to `Rail*` and calls `read_impl`. A `std::vector<Sensor<Rail>>` can hold `Rail` objects only if `Rail` is that base, and it cannot hold a `Temp` that derives from `Sensor<Temp>`. Those are different types. Heterogeneous storage needs another interface.

## 2. Fix the code

See [expression_add.cpp](expression_add.cpp). `Add` stores const references and computes the sum in `operator[]`. `main` keeps `a` and `b` alive for the indexes. Returning `Add` from a function that took the arrays by value would dangle. This solution does not do that.

## 3. System question

The diagnostic command needs a runtime list: a small abstract `Readable` with a virtual `read` and a name, or a type-erased owner of "read this sensor". The CRTP base stays the static fast path used by the control code that knows the concrete sensor. I refuse to delete objects through `Sensor<Derived>*`, and I refuse to add a virtual destructor to the CRTP base so it can be stored in a `vector` of base pointers. That mix gets the lifetime rules of both designs and the benefits of neither. The poll list owns the sensors, or it borrows them for the duration of the command with a lifetime that is obvious in the type.
