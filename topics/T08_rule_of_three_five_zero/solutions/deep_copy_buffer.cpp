#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

class Buffer {
 public:
  Buffer() = default;
  explicit Buffer(std::size_t size) : data_(new int[size]), size_(size) {}
  ~Buffer() { delete[] data_; }

  Buffer(const Buffer& other) : data_(new int[other.size_]), size_(other.size_) {
    std::copy(other.data_, other.data_ + other.size_, data_);
  }

  Buffer& operator=(const Buffer& other) {
    if (this != &other) {
      int* fresh = new int[other.size_];
      std::copy(other.data_, other.data_ + other.size_, fresh);
      delete[] data_;
      data_ = fresh;
      size_ = other.size_;
    }
    return *this;
  }

  Buffer(Buffer&& other) noexcept : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
  }

  Buffer& operator=(Buffer&& other) noexcept {
    if (this != &other) {
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      other.data_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  void fill(int value) {
    for (std::size_t i = 0; i < size_; ++i) {
      data_[i] = value;
    }
  }

  int at(std::size_t index) const { return data_[index]; }

 private:
  int* data_ = nullptr;
  std::size_t size_ = 0;
};

int main() {
  Buffer original(2);
  original.fill(9);
  Buffer copy = original;
  copy.fill(4);
  original = original;
  std::cout << "original=" << original.at(0) << " copy=" << copy.at(0) << '\n';
  return (original.at(0) == 9 && copy.at(0) == 4) ? 0 : 1;
}
