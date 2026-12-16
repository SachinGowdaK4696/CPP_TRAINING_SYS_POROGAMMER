#include <array>
#include <iostream>
#include <list>

int main() {
  std::array<int, 3> fixed{{1, 2, 3}};
  std::list<int> chain{1, 2, 3};
  auto head = chain.begin();
  chain.emplace_back(4);
  const int via_iterator = *head;
  std::cout << "fixed=" << fixed[2] << " head=" << via_iterator
            << " size=" << chain.size() << '\n';
  return (fixed[2] == 3 && via_iterator == 1 && chain.size() == 4) ? 0 : 1;
}
