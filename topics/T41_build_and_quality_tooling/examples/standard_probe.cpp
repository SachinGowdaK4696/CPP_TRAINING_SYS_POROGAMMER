#include <iostream>

int main() {
  static_assert(__cplusplus >= 201703L, "this course is built as C++17");
  std::cout << "cplusplus=" << __cplusplus << '\n';
  return 0;
}
