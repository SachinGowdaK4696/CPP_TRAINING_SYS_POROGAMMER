#include <iostream>

namespace proto {
struct Frame {
  int id;
};

int id_of(const Frame& frame) { return frame.id; }
}  // namespace proto

template <typename T>
int read_id(const T& value) {
  return id_of(value);
}

int main() {
  const proto::Frame frame{42};
  const int id = read_id(frame);
  std::cout << "id=" << id << '\n';
  return id == 42 ? 0 : 1;
}
