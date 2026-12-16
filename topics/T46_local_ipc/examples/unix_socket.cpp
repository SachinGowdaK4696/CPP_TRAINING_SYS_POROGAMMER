#include <sys/socket.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

int main() {
  int fds[2] = {-1, -1};
  if (::socketpair(AF_UNIX, SOCK_STREAM | SOCK_CLOEXEC, 0, fds) != 0) {
    return 1;
  }
  const char message[] = "uds";
  const bool wrote = ::write(fds[0], message, 3) == 3;
  char buffer[3] = {};
  const bool read = ::read(fds[1], buffer, 3) == 3;
  ::close(fds[0]);
  ::close(fds[1]);
  const bool same = std::memcmp(buffer, message, 3) == 0;
  std::cout << "unix_socket=" << same << '\n';
  return (wrote && read && same) ? 0 : 1;
}
