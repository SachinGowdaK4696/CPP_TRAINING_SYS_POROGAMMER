#include <poll.h>
#include <signal.h>
#include <sys/mman.h>
#include <sys/signalfd.h>
#include <sys/timerfd.h>
#include <unistd.h>

#include <cstdint>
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

 private:
  int fd_;
};

}  // namespace

int main() {
  const std::size_t bytes = 4096;
  void* mapped = mmap(nullptr, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (mapped == MAP_FAILED) {
    return 1;
  }
  auto* page = static_cast<unsigned char*>(mapped);
  page[0] = 0x5A;
  const bool page_ok = page[0] == 0x5A;
  if (munmap(mapped, bytes) != 0) {
    return 1;
  }

  Fd timer(timerfd_create(CLOCK_MONOTONIC, TFD_CLOEXEC));
  if (timer.get() < 0) {
    return 1;
  }
  itimerspec spec{};
  spec.it_value.tv_nsec = 1000000;
  if (timerfd_settime(timer.get(), 0, &spec, nullptr) != 0) {
    return 1;
  }
  pollfd timer_poll{};
  timer_poll.fd = timer.get();
  timer_poll.events = POLLIN;
  if (poll(&timer_poll, 1, 1000) <= 0) {
    return 1;
  }
  std::uint64_t expirations = 0;
  if (read(timer.get(), &expirations, sizeof expirations) != static_cast<ssize_t>(sizeof expirations)) {
    return 1;
  }

  sigset_t mask;
  sigemptyset(&mask);
  sigaddset(&mask, SIGUSR1);
  if (sigprocmask(SIG_BLOCK, &mask, nullptr) != 0) {
    return 1;
  }
  Fd signals(signalfd(-1, &mask, SFD_CLOEXEC));
  if (signals.get() < 0 || kill(getpid(), SIGUSR1) != 0) {
    return 1;
  }
  pollfd signal_poll{};
  signal_poll.fd = signals.get();
  signal_poll.events = POLLIN;
  if (poll(&signal_poll, 1, 1000) <= 0) {
    return 1;
  }
  signalfd_siginfo info{};
  if (read(signals.get(), &info, sizeof info) != static_cast<ssize_t>(sizeof info)) {
    return 1;
  }

  std::cout << "page=" << page_ok << " expirations=" << expirations << " signo=" << info.ssi_signo
            << '\n';
  return (page_ok && expirations >= 1 && info.ssi_signo == SIGUSR1) ? 0 : 1;
}
