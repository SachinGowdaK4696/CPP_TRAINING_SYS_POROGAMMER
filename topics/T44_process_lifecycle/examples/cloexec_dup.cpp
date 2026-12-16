#include <fcntl.h>
#include <unistd.h>

#include <iostream>

int main() {
  const int fd = ::open("/dev/null", O_RDONLY | O_CLOEXEC);
  if (fd < 0) {
    return 1;
  }
  const int flags = ::fcntl(fd, F_GETFD);
  const int duped = ::fcntl(fd, F_DUPFD_CLOEXEC, 0);
  if (duped < 0) {
    ::close(fd);
    return 1;
  }
  const int dup_flags = ::fcntl(duped, F_GETFD);
  ::close(duped);
  ::close(fd);
  const bool ok = (flags & FD_CLOEXEC) != 0 && (dup_flags & FD_CLOEXEC) != 0;
  std::cout << "cloexec=" << ok << '\n';
  return ok ? 0 : 1;
}
