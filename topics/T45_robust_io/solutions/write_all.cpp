#include <unistd.h>

#include <cerrno>
#include <cstring>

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

int main() {
  int fds[2] = {-1, -1};
  if (::pipe(fds) != 0) {
    return 1;
  }
  const char message[] = "retry-eintr";
  const auto length = sizeof(message) - 1;
  char buffer[sizeof(message)] = {};
  const bool ok = write_all(fds[1], message, length) == static_cast<ssize_t>(length) &&
                  ::read(fds[0], buffer, length) == static_cast<ssize_t>(length) &&
                  std::memcmp(buffer, message, length) == 0;
  ::close(fds[0]);
  ::close(fds[1]);
  return ok ? 0 : 1;
}
