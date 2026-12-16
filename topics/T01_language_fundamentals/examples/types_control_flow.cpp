#include <iostream>
#include <string_view>

namespace demo {
enum class Gate { Closed, Open };

std::string_view to_string(Gate gate) {
  switch (gate) {
    case Gate::Closed:
      return "closed";
    case Gate::Open:
      return "open";
  }
  return "unknown";
}
}  // namespace demo

int main() {
  const int samples = 4;
  int above = 0;
  for (int i = 0; i < samples; ++i) {
    const int reading = i * 10;
    if (reading >= 20) {
      ++above;
    }
  }

  demo::Gate gate = demo::Gate::Closed;
  if (above > 1) {
    gate = demo::Gate::Open;
  }

  std::cout << "above=" << above << " gate=" << demo::to_string(gate) << '\n';
  return above == 2 ? 0 : 1;
}
