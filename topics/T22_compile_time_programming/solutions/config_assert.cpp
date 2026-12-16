#include <iostream>

constexpr int kMaxChannels = 4;

constexpr int channel_ok(int count) { return count > 0 && count <= kMaxChannels; }

int main() {
  static_assert(kMaxChannels > 0, "channel count");
  static_assert(channel_ok(4), "upper bound");
  static_assert(!channel_ok(0), "reject zero");
  static_assert(!channel_ok(5), "reject overflow");
  std::cout << "channels=" << kMaxChannels << '\n';
  return channel_ok(2) ? 0 : 1;
}
