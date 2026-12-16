# T20 Solutions

## 1. Trace

`larger(3, 9)` deduces `T = int` and returns `9`. `larger(1, 2.0)` is ill-formed: the two arguments deduce different types and the template does not convert during deduction. `examples/templates_and_ctad.cpp` also shows an explicit specialization for `const char*` that is only selected when the template arguments match that specialization exactly.

## 2. Fix the code

See [ring_alias.cpp](ring_alias.cpp). `Ring` is a class template on the element type and the capacity. `push` returns false when the array is full. `IntRing<2>` is an alias template, so the type is `Ring<int, 2>`. The third push does not write past the array.

## 3. System question

One function template parameterized by the polynomial and the width, or a class template `Crc<Width>`, keeps the bit loop in one place. A non-type width makes `Crc<8>` and `Crc<16>` different types so a frame field cannot silently take the wrong one. The shared body has one test per width.

A full specialization is justified when one width is not the same algorithm: a table-driven CRC-32 with a different reflection rule, or a hardware instruction for 32-bit only. The specialization has to be tested on its own. It is not justified to "optimize" by forking the source and then letting the two copies drift. If the algorithms differ, the names should say so.
