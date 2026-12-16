#include <functional>
#include <iostream>
#include <utility>
#include <vector>

class Subject {
 public:
  void subscribe(std::function<void(int)> listener) { listeners_.push_back(std::move(listener)); }
  void publish(int value) {
    for (const std::function<void(int)>& listener : listeners_) {
      listener(value);
    }
  }

 private:
  std::vector<std::function<void(int)>> listeners_;
};

class Mode {
 public:
  virtual ~Mode() = default;
  virtual int on_sample(int value) const = 0;
};

class Running final : public Mode {
 public:
  int on_sample(int value) const override { return value; }
};

class Holding final : public Mode {
 public:
  int on_sample(int) const override { return 0; }
};

class SwapBuffer {
 public:
  void write(int value) { back_ = value; }
  void publish() { std::swap(front_, back_); }
  int read() const { return front_; }

 private:
  int front_ = 0;
  int back_ = 0;
};

int main() {
  int seen = -1;
  Subject subject;
  subject.subscribe([&seen](int value) { seen = value; });
  subject.publish(9);

  const Running running;
  const Holding holding;
  const Mode* mode = &holding;
  SwapBuffer buffer;
  buffer.write(4);
  buffer.publish();
  std::cout << "seen=" << seen << " held=" << mode->on_sample(5) << " front=" << buffer.read()
            << '\n';
  return (seen == 9 && mode->on_sample(5) == 0 && running.on_sample(5) == 5 && buffer.read() == 4)
             ? 0
             : 1;
}
