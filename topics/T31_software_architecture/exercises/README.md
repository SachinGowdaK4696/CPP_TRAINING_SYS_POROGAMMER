# T31 Exercises

## 1. Trace

`Device` holds `unique_ptr<Impl>` and `Impl` is incomplete in the class body. Why must the destructor be defined after `Impl` is complete? What does a client of the header gain if `Impl`'s fields change?

## 2. Fix the code

`Sampler` must not construct the log. It takes a `Log&`. `MemoryLog` stores the last line. `sampler.sample(7)` leaves the log holding `sample=7`.

```cpp
class Sampler {
 public:
  void sample(int value) { std::cout << value; }
};
```

The draft writes to the console and cannot be checked by a test without capturing stdout. A compiling solution is `../solutions/inject_logger.cpp`.

## 3. System question

A board support package includes the CAN stack, the filesystem, and the CLI in one `Board` class because each of them needed a GPIO. How would you split the layers, and which SOLID question is the one you would write on the review?
