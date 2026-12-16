#include <filesystem>
#include <iostream>

int main() {
  const std::filesystem::path log{"logs/adc.txt"};
  std::cout << "file=" << log.filename().string() << '\n';
  return (log.filename() == "adc.txt" && log.parent_path() == "logs") ? 0 : 1;
}
