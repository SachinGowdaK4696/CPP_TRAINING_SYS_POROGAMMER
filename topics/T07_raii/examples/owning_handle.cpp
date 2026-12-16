#include <iostream>
#include <mutex>
#include <utility>

class Handle {
 public:
  explicit Handle(int id) : id_(id) {}
  Handle(const Handle&) = delete;
  Handle& operator=(const Handle&) = delete;
  Handle(Handle&& other) noexcept : id_(other.id_) { other.id_ = kEmpty; }
  Handle& operator=(Handle&& other) noexcept {
    if (this != &other) {
      release();
      id_ = other.id_;
      other.id_ = kEmpty;
    }
    return *this;
  }
  ~Handle() { release(); }

  int get() const { return id_; }
  bool owns() const { return id_ != kEmpty; }

 private:
  static constexpr int kEmpty = -1;
  void release() {
    if (id_ != kEmpty) {
      id_ = kEmpty;
    }
  }
  int id_;
};

class Lock {
 public:
  explicit Lock(std::mutex& mutex) : mutex_(mutex) { mutex_.lock(); }
  Lock(const Lock&) = delete;
  Lock& operator=(const Lock&) = delete;
  ~Lock() { mutex_.unlock(); }

 private:
  std::mutex& mutex_;
};

int main() {
  Handle port(3);
  Handle moved = std::move(port);
  std::mutex mutex;
  int guarded = 0;
  {
    Lock lock(mutex);
    ++guarded;
  }
  std::cout << "owns=" << moved.owns() << " source=" << port.owns()
            << " guarded=" << guarded << '\n';
  return (moved.get() == 3 && !port.owns() && guarded == 1) ? 0 : 1;
}
