#include <iostream>
#include <type_traits>
#include <utility>
#include <vector>

template <typename... Ts>
auto fold_sum(Ts... values) {
  return (values + ...);
}

template <typename T, typename = void>
struct HasSize : std::false_type {};

template <typename T>
struct HasSize<T, std::void_t<decltype(std::declval<T>().size())>> : std::true_type {};

int main() {
  const int total = fold_sum(1, 2, 3, 4);
  static_assert(HasSize<std::vector<int>>::value, "vector has size");
  static_assert(!HasSize<int>::value, "int has no size");
  std::cout << "total=" << total << '\n';
  return total == 10 ? 0 : 1;
}
