#include <iostream>
#include <string>

struct Probe {
  explicit Probe(const char* label) : label_(label) {
    std::cout << "ctor " << label_ << '\n';
  }
  ~Probe() { std::cout << "dtor " << label_ << '\n'; }
  std::string label_;
};

// The mem-initializer lists second_ first on purpose. Members are still
// initialized in declaration order. -Wreorder is the compiler telling that
// truth; it is silenced on this class so the example remains a clean target.
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreorder"
#endif
struct Device {
  Device() : second_("second"), first_("first") {}
  Probe first_;
  Probe second_;
};
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

int main() {
  Device device;
  std::cout << "body\n";
  return (device.first_.label_ == "first" && device.second_.label_ == "second") ? 0 : 1;
}
