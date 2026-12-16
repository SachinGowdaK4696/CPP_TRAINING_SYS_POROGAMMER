#include <iostream>
#include <memory>
#include <string>

class Channel {
 public:
  explicit Channel(std::string name) : name_(std::move(name)) {}
  virtual ~Channel() = default;
  virtual std::string name() const { return name_; }

 private:
  std::string name_;
};

class UartChannel final : public Channel {
 public:
  explicit UartChannel(std::string name) : Channel(std::move(name)) {}
  std::string name() const override { return "uart:" + Channel::name(); }
};

int main() {
  std::unique_ptr<Channel> channel = std::make_unique<UartChannel>("ttyS0");
  const std::string label = channel->name();
  std::cout << label << '\n';
  return label == "uart:ttyS0" ? 0 : 1;
}
