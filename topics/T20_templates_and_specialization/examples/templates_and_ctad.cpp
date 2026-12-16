#include <iostream>
#include <utility>

template <typename T>
T larger(T a, T b) {
  return (a < b) ? b : a;
}

template <>
const char* larger<const char*>(const char* a, const char* b) {
  return (a[0] < b[0]) ? b : a;
}

template <typename T, int Limit>
struct Clamp {
  T value;
  explicit Clamp(T input) : value(input < Limit ? input : T{Limit}) {}
};

int main() {
  const int hi = larger(3, 9);
  const char* word = larger<const char*>("adc", "rail");
  Clamp<int, 10> clamped{15};
  std::pair names{1, 2};
  std::cout << "hi=" << hi << " word=" << word << " clamp=" << clamped.value
            << " sum=" << (names.first + names.second) << '\n';
  return (hi == 9 && word[0] == 'r' && clamped.value == 10 && names.first == 1) ? 0 : 1;
}
