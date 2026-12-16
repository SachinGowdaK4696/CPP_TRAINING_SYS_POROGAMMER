#include <iostream>
#include <string>
#include <vector>

int main() {
  std::vector<int> values{1, 2, 3};
  std::string label{"adc"};
  const int count = static_cast<int>(values.size());
  std::cout << "count=" << count << " label=" << label << '\n';
  return (count == 3 && label == "adc") ? 0 : 1;
}
