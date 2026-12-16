#include <iostream>

bool at_index(const int* data, int length, int index, int& out) {
  if (data == nullptr || index < 0 || index >= length) {
    return false;
  }
  out = data[index];
  return true;
}

int main() {
  const int samples[] = {4, 5, 6};
  int value = 0;
  const bool ok = at_index(samples, 3, 1, value);
  const bool rejected = !at_index(samples, 3, 3, value);
  const bool missing = !at_index(nullptr, 3, 0, value);
  std::cout << "value=" << value << '\n';
  return (ok && value == 5 && rejected && missing) ? 0 : 1;
}
