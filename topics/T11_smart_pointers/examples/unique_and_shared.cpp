#include <iostream>
#include <memory>
#include <string>
#include <utility>

struct Sample {
  explicit Sample(std::string name) : name(std::move(name)) {}
  std::string name;
};

int main() {
  std::unique_ptr<Sample> owned = std::make_unique<Sample>("rail");
  std::unique_ptr<Sample> moved = std::move(owned);
  std::shared_ptr<Sample> shared = std::make_shared<Sample>(moved->name);
  std::shared_ptr<Sample> alias = shared;
  std::cout << "unique=" << moved->name << " shared=" << alias.use_count() << '\n';
  return (owned == nullptr && moved->name == "rail" && alias.use_count() == 2) ? 0 : 1;
}
