#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>

#include <cstring>
#include <iostream>

namespace {

int count_fds() {
  DIR* dir = ::opendir("/proc/self/fd");
  if (dir == nullptr) {
    return -1;
  }
  int count = 0;
  while (const dirent* entry = ::readdir(dir)) {
    if (std::strcmp(entry->d_name, ".") == 0 || std::strcmp(entry->d_name, "..") == 0) {
      continue;
    }
    ++count;
  }
  ::closedir(dir);
  return count;
}

}  // namespace

int main() {
  const int before = count_fds();
  const int fd = ::open("/dev/null", O_RDONLY | O_CLOEXEC);
  const int during = count_fds();
  if (fd >= 0) {
    ::close(fd);
  }
  const int after = count_fds();
  std::cout << "fds " << before << " -> " << during << " -> " << after << '\n';
  return (fd >= 0 && before >= 0 && during == before + 1 && after == before) ? 0 : 1;
}
