#include <sys/wait.h>
#include <unistd.h>

#include <cerrno>

int main() {
  const pid_t pid = ::fork();
  if (pid < 0) {
    return 1;
  }
  if (pid == 0) {
    ::execlp("true", "true", static_cast<char*>(nullptr));
    _exit(127);
  }
  int status = 0;
  pid_t got = -1;
  do {
    got = ::waitpid(pid, &status, 0);
  } while (got < 0 && errno == EINTR);
  return (got == pid && WIFEXITED(status) && WEXITSTATUS(status) == 0) ? 0 : 1;
}
