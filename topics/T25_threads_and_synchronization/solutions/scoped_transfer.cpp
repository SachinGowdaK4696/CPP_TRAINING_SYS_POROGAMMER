#include <iostream>
#include <mutex>

class Accounts {
 public:
  void transfer(int amount) {
    std::scoped_lock lock(from_, to_);
    from_balance_ -= amount;
    to_balance_ += amount;
  }

  int from_balance() const {
    std::lock_guard<std::mutex> lock(from_);
    return from_balance_;
  }

  int to_balance() const {
    std::lock_guard<std::mutex> lock(to_);
    return to_balance_;
  }

 private:
  mutable std::mutex from_;
  mutable std::mutex to_;
  int from_balance_ = 10;
  int to_balance_ = 0;
};

int main() {
  Accounts accounts;
  accounts.transfer(4);
  std::cout << "from=" << accounts.from_balance() << " to=" << accounts.to_balance() << '\n';
  return (accounts.from_balance() == 6 && accounts.to_balance() == 4) ? 0 : 1;
}
