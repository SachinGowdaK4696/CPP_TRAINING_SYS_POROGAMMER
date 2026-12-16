# T08 Exercises

## 1. Trace

`Buffer` owns `int*` with a deep copy constructor and a destructor. `Buffer a(2); Buffer b = a;` then both leave scope. How many arrays are allocated, and how many are deleted?

## 2. Fix the code

The assignment operator deletes its buffer, then allocates, and it shares no storage with the source. Self-assignment (`original = original`) must leave the values intact. A copy must be independent: filling the copy must not change the original. Also define move operations so a moved-from buffer owns `nullptr`.

```cpp
class Buffer {
 public:
  explicit Buffer(std::size_t size) : data_(new int[size]), size_(size) {}
  ~Buffer() { delete[] data_; }
  Buffer(const Buffer& other) : data_(other.data_), size_(other.size_) {}
  Buffer& operator=(const Buffer& other) {
    delete[] data_;
    data_ = new int[other.size_];
    size_ = other.size_;
    return *this;
  }
 private:
  int* data_;
  std::size_t size_;
};
```

The copy constructor is shallow, and the assignment frees `*this` before reading `other` when they are the same object. Do not run that assignment. A compiling solution is `../solutions/deep_copy_buffer.cpp`.

## 3. System question

A packet type holds `std::vector<std::uint8_t> payload` and `std::uint32_t id`. Someone adds a destructor that prints the id, and a hot path `std::vector<Packet>` starts copying on every growth. What rule did the type used to follow, what did the destructor change, and what would you do if the log line is actually required?
