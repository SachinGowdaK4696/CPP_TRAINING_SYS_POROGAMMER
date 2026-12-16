#include <sys/epoll.h>
#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>

namespace {

class Fd {
 public:
  explicit Fd(int fd) : fd_(fd) {}
  Fd(const Fd&) = delete;
  Fd& operator=(const Fd&) = delete;
  ~Fd() {
    if (fd_ >= 0) {
      close(fd_);
    }
  }
  int get() const { return fd_; }
  bool ok() const { return fd_ >= 0; }

 private:
  int fd_;
};

}  // namespace

int main() {
  int raw[2] = {-1, -1};
  if (pipe(raw) != 0) {
    return 1;
  }
  Fd read_end(raw[0]);
  Fd write_end(raw[1]);
  Fd epoll_fd(epoll_create1(EPOLL_CLOEXEC));
  if (!epoll_fd.ok()) {
    return 1;
  }

  epoll_event event{};
  event.events = EPOLLIN;
  event.data.fd = read_end.get();
  if (epoll_ctl(epoll_fd.get(), EPOLL_CTL_ADD, read_end.get(), &event) != 0) {
    return 1;
  }

  const char bytes[] = {'h', 'i'};
  if (write(write_end.get(), bytes, sizeof bytes) != static_cast<ssize_t>(sizeof bytes)) {
    return 1;
  }

  epoll_event ready{};
  const int waited = epoll_wait(epoll_fd.get(), &ready, 1, 1000);
  if (waited != 1 || ready.data.fd != read_end.get()) {
    return 1;
  }

  char got[2] = {};
  if (read(read_end.get(), got, sizeof got) != static_cast<ssize_t>(sizeof got)) {
    return 1;
  }
  std::cout << "got=" << got[0] << got[1] << '\n';
  return (got[0] == 'h' && got[1] == 'i') ? 0 : 1;
}
