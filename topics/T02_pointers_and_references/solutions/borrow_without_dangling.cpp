#include <iostream>
#include <string>

void append_unit(std::string& text) { text += " mV"; }

const int& larger(const int& a, const int& b) { return (a < b) ? b : a; }

int main() {
  std::string label = "rail";
  append_unit(label);

  int primary = 3300;
  int backup = 5000;
  const int& chosen = larger(primary, backup);

  int local = 12;
  int* observer = &local;

  std::cout << label << " chosen=" << chosen << " observed=" << *observer << '\n';
  return (label == "rail mV" && chosen == 5000 && *observer == 12) ? 0 : 1;
}
