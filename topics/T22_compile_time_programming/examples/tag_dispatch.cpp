#include <iostream>

struct Checked {};
struct Saturating {};

int apply(int value, int limit, Checked) {
  return value <= limit ? value : -1;
}

int apply(int value, int limit, Saturating) {
  return value <= limit ? value : limit;
}

int main() {
  const int checked = apply(12, 10, Checked{});
  const int saturated = apply(12, 10, Saturating{});
  std::cout << "checked=" << checked << " saturated=" << saturated << '\n';
  return (checked == -1 && saturated == 10) ? 0 : 1;
}
