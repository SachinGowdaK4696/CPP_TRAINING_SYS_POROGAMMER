#include <unistd.h>

#include <cerrno>
#include <cstring>
#include <iostream>

namespace {

ssize_t write_all(int fd, const char* data, std::size_t length) {
  std::size_t done = 0;
  while (done < length) {
    const ssize_t n = ::write(fd, data + done, length - done);
    if (n > 0) {
      done += static_cast<std::size_t>(n);
      continue;
    }
    if (n < 0 && errno == EINTR) {
      continue;
    }
    return -1;
  }
  return static_cast<ssize_t>(done);
}

ssize_t read_all(int fd, char* data, std::size_t length) {
  std::size_t done = 0;
  while (done < length) {
    const ssize_t n = ::read(fd, data + done, length - done);
    if (n > 0) {
      done += static_cast<std::size_t>(n);
      continue;
    }
    if (n < 0 && errno == EINTR) {
      continue;
    }
    if (n == 0) {
      break;
    }
    return -1;
  }
  return static_cast<ssize_t>(done);
}

}  // namespace

int main() {
  int fds[2] = {-1, -1};
  if (::pipe(fds) != 0) {
    return 1;
  }
  const char message[] = "partial-io";
  const std::size_t length = sizeof(message) - 1;
  const bool wrote = write_all(fds[1], message, length) == static_cast<ssize_t>(length);
  char buffer[sizeof(message)] = {};
  const bool read = read_all(fds[0], buffer, length) == static_cast<ssize_t>(length);
  ::close(fds[0]);
  ::close(fds[1]);
  const bool same = std::memcmp(buffer, message, length) == 0;
  std::cout << "bytes=" << length << '\n';
  return (wrote && read && same) ? 0 : 1;
}
