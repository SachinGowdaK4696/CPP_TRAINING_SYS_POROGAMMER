#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

int main() {
  int raw[2] = {-1, -1};
  if (pipe(raw) != 0) {
    return 1;
  }
  const pid_t child = fork();
  if (child < 0) {
    close(raw[0]);
    close(raw[1]);
    return 1;
  }
  if (child == 0) {
    close(raw[0]);
    const char byte = 'z';
    const ssize_t wrote = write(raw[1], &byte, 1);
    close(raw[1]);
    _exit(wrote == 1 ? 0 : 1);
  }

  close(raw[1]);
  char byte = 0;
  const ssize_t got = read(raw[0], &byte, 1);
  close(raw[0]);
  int status = 0;
  if (waitpid(child, &status, 0) < 0) {
    return 1;
  }
  std::cout << "byte=" << byte << '\n';
  return (got == 1 && byte == 'z' && WIFEXITED(status) && WEXITSTATUS(status) == 0) ? 0 : 1;
}
