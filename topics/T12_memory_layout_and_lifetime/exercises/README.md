# T12 Exercises

## 1. Trace

`Frame` has `uint8_t id`, then `uint32_t ticks`, then `uint8_t flags`. Why can `sizeof(Frame)` be greater than 6, and which trait tells you the bytes may be copied with `memcpy`?

## 2. Fix the code

Construct a `Sample{11}` in an aligned `unsigned char` buffer using placement new. Read `value`, then call the destructor explicitly. Do not `delete` the pointer.

```cpp
unsigned char storage[sizeof(Sample)];
Sample* sample = new Sample{11};
delete sample;
```

The exercise's `new` allocates on the heap and ignores `storage`. A compiling solution is `../solutions/aligned_placement.cpp`.

## 3. System question

A driver class has `const std::string& name_` and a constructor `Driver(const std::string& name) : name_(name) {}`. Callers write `Driver d("adc0");`. How long do the characters live, and what member would you accept instead?
