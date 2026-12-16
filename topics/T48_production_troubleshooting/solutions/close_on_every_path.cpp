#include <fcntl.h>
#include <unistd.h>

#include <iostream>

class Fd {
 public:
  explicit Fd(int fd) : fd_(fd) {}
  ~Fd() {
    if (fd_ >= 0) {
      ::close(fd_);
    }
  }
  Fd(const Fd&) = delete;
  Fd& operator=(const Fd&) = delete;
  int get() const { return fd_; }

 private:
  int fd_;
};

int read_dev_null() {
  Fd fd(::open("/dev/null", O_RDONLY | O_CLOEXEC));
  if (fd.get() < 0) {
    return 1;
  }
  char byte = 1;
  const ssize_t n = ::read(fd.get(), &byte, 1);
  return n == 0 ? 0 : 1;
}

int main() {
  const int rc = read_dev_null();
  std::cout << "eof=" << (rc == 0) << '\n';
  return rc;
}
