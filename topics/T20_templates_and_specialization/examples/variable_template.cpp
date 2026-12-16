#include <iostream>

template <int N>
constexpr int kSquares = N * N;

template <typename T>
constexpr bool kIsByte = sizeof(T) == 1;

int main() {
  static_assert(kSquares<4> == 16, "variable template");
  static_assert(kIsByte<char>, "char is one byte");
  std::cout << "square=" << kSquares<4> << '\n';
  return kSquares<4> == 16 ? 0 : 1;
}
