#include <array>
#include <condition_variable>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <thread>

namespace {

struct Record {
  int severity = 0;
  std::array<char, 32> text{};
};

class Logger {
 public:
  Logger() : worker_([this] { run(); }) {}
  Logger(const Logger&) = delete;
  Logger& operator=(const Logger&) = delete;
  ~Logger() { stop(); }

  bool submit(Record record) {
    std::lock_guard<std::mutex> lock(mutex_);
    if (stop_ || size_ == kCapacity) {
      if (!stop_) {
        ++dropped_;
      }
      return false;
    }
    slots_[tail_] = record;
    tail_ = (tail_ + 1) % kCapacity;
    ++size_;
    cv_.notify_one();
    return true;
  }

  void release() {
    std::lock_guard<std::mutex> lock(mutex_);
    hold_ = false;
    cv_.notify_all();
  }

  void stop() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      stop_ = true;
    }
    cv_.notify_all();
    if (worker_.joinable()) {
      worker_.join();
    }
  }

  int dropped() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return dropped_;
  }
  int drained() const { return drained_; }

 private:
  void run() {
    for (;;) {
      Record record;
      {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this] { return stop_ || (!hold_ && size_ > 0); });
        if (size_ == 0) {
          return;
        }
        record = slots_[head_];
        head_ = (head_ + 1) % kCapacity;
        --size_;
      }
      drained_ += record.severity >= 0 ? 1 : 0;
    }
  }

  static constexpr std::size_t kCapacity = 4;
  std::array<Record, kCapacity> slots_{};
  std::size_t head_ = 0;
  std::size_t tail_ = 0;
  std::size_t size_ = 0;
  int dropped_ = 0;
  int drained_ = 0;
  bool hold_ = true;
  bool stop_ = false;
  mutable std::mutex mutex_;
  std::condition_variable cv_;
  std::thread worker_;
};

}  // namespace

int main() {
  Logger logger;
  constexpr int kSubmitted = 6;
  int accepted = 0;
  for (int i = 0; i < kSubmitted; ++i) {
    Record record;
    record.severity = 1;
    record.text[0] = static_cast<char>('a' + i);
    if (logger.submit(record)) {
      ++accepted;
    }
  }
  logger.release();
  logger.stop();
  const bool accounted = logger.drained() + logger.dropped() == kSubmitted;
  std::cout << "accepted=" << accepted << " drained=" << logger.drained()
            << " dropped=" << logger.dropped() << '\n';
  return (accounted && logger.dropped() == kSubmitted - accepted && accepted == 4 &&
          logger.drained() == accepted)
             ? 0
             : 1;
}
