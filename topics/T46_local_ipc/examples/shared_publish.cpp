#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <atomic>
#include <chrono>
#include <iostream>
#include <new>
#include <thread>

struct Pub {
  std::atomic<int> ready;
  int value;
};

int main() {
  static_assert(std::atomic<int>::is_always_lock_free, "shared atomic needs a lock-free int");
  void* memory = ::mmap(nullptr, sizeof(Pub), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  if (memory == MAP_FAILED) {
    return 1;
  }
  auto* pub = new (memory) Pub;
  pub->ready.store(0, std::memory_order_relaxed);
  pub->value = 0;

  const pid_t pid = ::fork();
  if (pid < 0) {
    pub->~Pub();
    ::munmap(memory, sizeof(Pub));
    return 1;
  }
  if (pid == 0) {
    pub->value = 42;
    pub->ready.store(1, std::memory_order_release);
    _exit(0);
  }

  bool saw = false;
  for (int attempt = 0; attempt < 1000; ++attempt) {
    if (pub->ready.load(std::memory_order_acquire) == 1) {
      saw = true;
      break;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
  }
  int status = 0;
  ::waitpid(pid, &status, 0);
  const int value = pub->value;
  pub->~Pub();
  ::munmap(memory, sizeof(Pub));
  std::cout << "published=" << value << '\n';
  return (saw && value == 42 && WIFEXITED(status)) ? 0 : 1;
}
