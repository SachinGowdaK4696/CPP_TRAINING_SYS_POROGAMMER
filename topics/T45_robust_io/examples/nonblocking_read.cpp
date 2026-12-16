#include <fcntl.h>
#include <unistd.h>

#include <cerrno>
#include <iostream>

int main() {
  int fds[2] = {-1, -1};
  if (::pipe(fds) != 0) {
    return 1;
  }
  const int flags = ::fcntl(fds[0], F_GETFL);
  if (flags < 0 || ::fcntl(fds[0], F_SETFL, flags | O_NONBLOCK) < 0) {
    ::close(fds[0]);
    ::close(fds[1]);
    return 1;
  }
  char byte = 0;
  const ssize_t n = ::read(fds[0], &byte, 1);
  const int error = errno;
  ::close(fds[0]);
  ::close(fds[1]);
  const bool ok = n < 0 && (error == EAGAIN || error == EWOULDBLOCK);
  std::cout << "eagain=" << ok << '\n';
  return ok ? 0 : 1;
}
