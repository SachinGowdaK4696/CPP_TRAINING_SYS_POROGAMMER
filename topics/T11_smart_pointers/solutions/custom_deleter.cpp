#include <iostream>
#include <memory>

struct Port {
  int fd;
};

void close_port(Port* port) {
  if (port != nullptr && port->fd >= 0) {
    port->fd = -1;
  }
  delete port;
}

int main() {
  std::unique_ptr<Port, void (*)(Port*)> port(new Port{4}, &close_port);
  const int fd = port->fd;
  port.reset();
  std::cout << "fd=" << fd << " empty=" << (port == nullptr) << '\n';
  return (fd == 4 && port == nullptr) ? 0 : 1;
}
