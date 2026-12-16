#include <iostream>
#include <string>

class Logger {
 public:
  void log(const std::string& line) { last_ = line; }
  const std::string& last() const { return last_; }

 private:
  std::string last_;
};

class Sampler {
 public:
  explicit Sampler(Logger& logger) : logger_(logger) {}
  void sample(int value) { logger_.log("sample=" + std::to_string(value)); }

 private:
  Logger& logger_;
};

int main() {
  Logger logger;
  Sampler sampler(logger);
  sampler.sample(7);
  std::cout << logger.last() << '\n';
  return logger.last() == "sample=7" ? 0 : 1;
}
