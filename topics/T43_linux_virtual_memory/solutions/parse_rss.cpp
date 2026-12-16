#include <cstdlib>
#include <iostream>
#include <string>

long kb_field(const std::string& text, const std::string& key) {
  const std::string prefix = key + ":";
  std::size_t pos = 0;
  while (pos < text.size()) {
    const std::size_t end = text.find('\n', pos);
    const std::size_t count = (end == std::string::npos) ? std::string::npos : end - pos;
    const std::string line = text.substr(pos, count);
    if (line.compare(0, prefix.size(), prefix) == 0) {
      return std::strtol(line.c_str() + prefix.size(), nullptr, 10);
    }
    if (end == std::string::npos) {
      break;
    }
    pos = end + 1;
  }
  return -1;
}

int main() {
  const char* text =
      "VmPeak:\t2000 kB\n"
      "VmSize:\t1800 kB\n"
      "VmRSS:\t900 kB\n"
      "RssAnon:\t800 kB\n";
  const long rss = kb_field(text, "VmRSS");
  const long size = kb_field(text, "VmSize");
  std::cout << "rss=" << rss << " size=" << size << '\n';
  return (rss == 900 && size == 1800) ? 0 : 1;
}
