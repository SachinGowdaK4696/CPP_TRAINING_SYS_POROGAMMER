#include <iostream>
#include <string>
#include <utility>

class Log {
 public:
  virtual ~Log() = default;
  virtual void write(const std::string& line) = 0;
};

class MemoryLog final : public Log {
 public:
  void write(const std::string& line) override { last_ = line; }
  const std::string& last() const { return last_; }

 private:
  std::string last_;
};

class Sampler {
 public:
  explicit Sampler(Log& log) : log_(log) {}
  void sample(int value) { log_.write("sample=" + std::to_string(value)); }

 private:
  Log& log_;
};

int main() {
  MemoryLog log;
  Sampler sampler(log);
  sampler.sample(7);
  std::cout << log.last() << '\n';
  return log.last() == "sample=7" ? 0 : 1;
}
