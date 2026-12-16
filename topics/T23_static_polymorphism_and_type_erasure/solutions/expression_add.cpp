#include <array>
#include <iostream>

template <typename L, typename R>
struct Add {
  const L& left;
  const R& right;
  int operator[](int index) const { return left[index] + right[index]; }
};

template <typename L, typename R>
Add<L, R> add(const L& left, const R& right) {
  return Add<L, R>{left, right};
}

int main() {
  const std::array<int, 2> a{{1, 2}};
  const std::array<int, 2> b{{10, 20}};
  const auto sum = add(a, b);
  std::cout << "sum0=" << sum[0] << '\n';
  return (sum[0] == 11 && sum[1] == 22) ? 0 : 1;
}
