#include <iostream>
#include <utility>
#include <vector>

class Samples {
 public:
  void replace(std::vector<int> next) noexcept { data_.swap(next); }
  const std::vector<int>& get() const noexcept { return data_; }

 private:
  std::vector<int> data_;
};

int main() {
  Samples samples;
  samples.replace(std::vector<int>{1, 2, 3});
  std::vector<int> empty;
  samples.replace(std::move(empty));
  samples.replace(std::vector<int>{9});
  std::cout << "size=" << samples.get().size() << '\n';
  return samples.get().size() == 1 && samples.get()[0] == 9 ? 0 : 1;
}
