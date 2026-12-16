#include <iostream>
#include <memory>
#include <utility>

class Call {
 public:
  template <typename F>
  explicit Call(F function) : impl_(std::make_unique<Model<F>>(std::move(function))) {}

  int operator()(int value) const { return impl_->invoke(value); }

 private:
  struct Concept {
    virtual ~Concept() = default;
    virtual int invoke(int value) const = 0;
  };

  template <typename F>
  struct Model final : Concept {
    explicit Model(F function) : function_(std::move(function)) {}
    int invoke(int value) const override { return function_(value); }
    F function_;
  };

  std::unique_ptr<Concept> impl_;
};

int twice(int value) { return value * 2; }

int main() {
  Call call(twice);
  const int doubled = call(21);
  Call add_one([](int value) { return value + 1; });
  std::cout << "doubled=" << doubled << " next=" << add_one(21) << '\n';
  return (doubled == 42 && add_one(21) == 22) ? 0 : 1;
}
