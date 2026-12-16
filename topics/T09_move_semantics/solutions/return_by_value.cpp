#include <iostream>
#include <string>
#include <utility>

std::string make_label(int id) {
  std::string label = "sensor-";
  label += std::to_string(id);
  return label;
}

int main() {
  std::string label = make_label(4);
  std::string moved = std::move(label);
  label = "unused";
  std::cout << "moved=" << moved << " label=" << label << '\n';
  return (moved == "sensor-4" && label == "unused") ? 0 : 1;
}
