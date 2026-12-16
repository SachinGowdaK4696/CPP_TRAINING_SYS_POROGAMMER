#include <iostream>
#include <type_traits>

constexpr int kScale[4] = {1, 2, 4, 8};

constexpr int scale_of(int index) { return kScale[index]; }

template <typename T>
int describe(T) {
  if constexpr (std::is_integral_v<T>) {
    return 1;
  } else {
    return 2;
  }
}

int main() {
  static_assert(scale_of(2) == 4, "lookup");
  std::cout << "scale=" << scale_of(3) << " kind=" << describe(1) << '\n';
  return (scale_of(3) == 8 && describe(1) == 1 && describe(1.0) == 2) ? 0 : 1;
}
