#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include <atomic>
#include <cerrno>
#include <cstring>
#include <iostream>
#include <thread>

namespace {

class Fd {
 public:
  explicit Fd(int fd = -1) : fd_(fd) {}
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

void set_timeout(int fd) {
  timeval tv{};
  tv.tv_sec = 2;
  ::setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
  ::setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
}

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
  Fd listen_fd(::socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0));
  if (listen_fd.get() < 0) {
    return 1;
  }
  set_timeout(listen_fd.get());
  const int yes = 1;
  ::setsockopt(listen_fd.get(), SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

  sockaddr_in address{};
  address.sin_family = AF_INET;
  address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  address.sin_port = htons(0);
  if (::bind(listen_fd.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0 ||
      ::listen(listen_fd.get(), 1) < 0) {
    return 1;
  }
  socklen_t length = sizeof(address);
  if (::getsockname(listen_fd.get(), reinterpret_cast<sockaddr*>(&address), &length) < 0) {
    return 1;
  }

  std::atomic<int> server_ok{0};
  const int listen_raw = listen_fd.get();
  std::thread server([listen_raw, &server_ok] {
    Fd client(::accept(listen_raw, nullptr, nullptr));
    if (client.get() < 0) {
      server_ok.store(-1);
      return;
    }
    set_timeout(client.get());
    char buffer[4] = {};
    if (read_all(client.get(), buffer, 4) == 4 && write_all(client.get(), buffer, 4) == 4) {
      server_ok.store(1);
    } else {
      server_ok.store(-1);
    }
  });

  Fd client(::socket(AF_INET, SOCK_STREAM | SOCK_CLOEXEC, 0));
  set_timeout(client.get());
  const bool connected =
      client.get() >= 0 &&
      ::connect(client.get(), reinterpret_cast<sockaddr*>(&address), sizeof(address)) == 0;
  const char message[4] = {'p', 'i', 'n', 'g'};
  char back[4] = {};
  const bool echoed = connected && write_all(client.get(), message, 4) == 4 &&
                      read_all(client.get(), back, 4) == 4 && std::memcmp(message, back, 4) == 0;
  server.join();
  std::cout << "echo=" << echoed << '\n';
  return (echoed && server_ok.load() == 1) ? 0 : 1;
}
