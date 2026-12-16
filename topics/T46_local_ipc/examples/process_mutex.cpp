#include <pthread.h>
#include <sys/mman.h>
#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

struct Block {
  pthread_mutex_t mutex;
  int value;
};

int main() {
  void* memory = ::mmap(nullptr, sizeof(Block), PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
  if (memory == MAP_FAILED) {
    return 1;
  }
  auto* block = static_cast<Block*>(memory);
  block->value = 0;

  pthread_mutexattr_t attr;
  if (pthread_mutexattr_init(&attr) != 0) {
    ::munmap(memory, sizeof(Block));
    return 1;
  }
  if (pthread_mutexattr_setpshared(&attr, PTHREAD_PROCESS_SHARED) != 0 ||
      pthread_mutex_init(&block->mutex, &attr) != 0) {
    pthread_mutexattr_destroy(&attr);
    ::munmap(memory, sizeof(Block));
    return 1;
  }
  pthread_mutexattr_destroy(&attr);

  const pid_t pid = ::fork();
  if (pid < 0) {
    pthread_mutex_destroy(&block->mutex);
    ::munmap(memory, sizeof(Block));
    return 1;
  }
  if (pid == 0) {
    pthread_mutex_lock(&block->mutex);
    block->value = 7;
    pthread_mutex_unlock(&block->mutex);
    _exit(0);
  }

  int status = 0;
  const pid_t got = ::waitpid(pid, &status, 0);
  pthread_mutex_lock(&block->mutex);
  const int value = block->value;
  pthread_mutex_unlock(&block->mutex);
  pthread_mutex_destroy(&block->mutex);
  ::munmap(memory, sizeof(Block));
  std::cout << "shared=" << value << '\n';
  return (got == pid && value == 7 && WIFEXITED(status) && WEXITSTATUS(status) == 0) ? 0 : 1;
}
