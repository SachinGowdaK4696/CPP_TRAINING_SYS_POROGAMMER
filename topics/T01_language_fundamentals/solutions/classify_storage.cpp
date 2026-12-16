#include <iostream>

namespace {
int process_count = 0;

int next_id() {
  static int id = 0;
  return ++id;
}

int average_of_two(int a, int b) {
  const int sum = a + b;
  return sum / 2;
}
}  // namespace

int main() {
  ++process_count;
  const int id = next_id();
  const int other = next_id();
  const int mean = average_of_two(3, 8);
  std::cout << "process_count=" << process_count << " ids=" << id << ',' << other
            << " mean=" << mean << '\n';
  return (process_count == 1 && id == 1 && other == 2 && mean == 5) ? 0 : 1;
}
