#include <array>
#include <deque>
#include <iostream>

int main() {
  std::array<int, 3> fixed{{1, 2, 3}};
  std::deque<int> both_ends;
  both_ends.push_back(2);
  both_ends.push_front(1);
  both_ends.push_back(3);
  const int sum = fixed[0] + both_ends.front() + both_ends.back();
  std::cout << "sum=" << sum << " deque=" << both_ends.size() << '\n';
  return (sum == 5 && both_ends.size() == 3) ? 0 : 1;
}
