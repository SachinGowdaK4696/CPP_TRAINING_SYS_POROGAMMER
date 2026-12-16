#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace {

long status_kb(const char* key) {
  std::ifstream in("/proc/self/status");
  if (!in) {
    return -1;
  }
  const std::string prefix = std::string(key) + ":";
  std::string line;
  while (std::getline(in, line)) {
    if (line.compare(0, prefix.size(), prefix) != 0) {
      continue;
    }
    return std::strtol(line.c_str() + prefix.size(), nullptr, 10);
  }
  return -1;
}

long pss_kb() {
  std::ifstream in("/proc/self/smaps_rollup");
  if (!in) {
    in.open("/proc/self/smaps");
  }
  long total = 0;
  std::string line;
  while (std::getline(in, line)) {
    if (line.compare(0, 4, "Pss:") != 0) {
      continue;
    }
    total += std::strtol(line.c_str() + 4, nullptr, 10);
  }
  return total;
}

}  // namespace

int main() {
  const long rss_before = status_kb("VmRSS");
  const long size_before = status_kb("VmSize");
  if (rss_before < 0 || size_before < 0) {
    return 1;
  }

  constexpr std::size_t kBytes = 8 * 1024 * 1024;
  std::vector<unsigned char> block(kBytes);
  for (std::size_t i = 0; i < block.size(); i += 4096) {
    block[i] = 1;
  }

  const long rss_after = status_kb("VmRSS");
  const long size_after = status_kb("VmSize");
  std::cout << "VmSize_kB " << size_before << " -> " << size_after << " VmRSS_kB " << rss_before
            << " -> " << rss_after << " Pss_kB " << pss_kb() << '\n';
  return (rss_after >= rss_before && size_after > 0) ? 0 : 1;
}
