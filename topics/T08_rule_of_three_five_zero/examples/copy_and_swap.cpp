#include <algorithm>
#include <cstddef>
#include <iostream>
#include <utility>

class Buffer {
 public:
  explicit Buffer(std::size_t size)
      : data_(size == 0 ? nullptr : new int[size]), size_(size) {
    for (std::size_t i = 0; i < size_; ++i) {
      data_[i] = static_cast<int>(i + 1);
    }
  }

  ~Buffer() { delete[] data_; }

  Buffer(const Buffer& other)
      : data_(other.size_ == 0 ? nullptr : new int[other.size_]), size_(other.size_) {
    std::copy(other.data_, other.data_ + other.size_, data_);
  }

  Buffer(Buffer&& other) noexcept : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
  }

  Buffer& operator=(Buffer other) noexcept {
    swap(other);
    return *this;
  }

  void swap(Buffer& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
  }

  int first() const { return size_ == 0 ? 0 : data_[0]; }
  std::size_t size() const { return size_; }

 private:
  int* data_;
  std::size_t size_;
};

int main() {
  Buffer original(3);
  Buffer copy = original;
  copy = original;
  Buffer moved = std::move(original);
  std::cout << "copy=" << copy.first() << " moved=" << moved.first()
            << " source=" << original.size() << '\n';
  return (copy.first() == 1 && moved.first() == 1 && original.size() == 0) ? 0 : 1;
}
