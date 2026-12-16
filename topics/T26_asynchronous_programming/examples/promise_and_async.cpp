#include <future>
#include <iostream>
#include <thread>
#include <utility>

int main() {
  std::promise<int> promise;
  std::future<int> future = promise.get_future();
  std::thread worker([promise = std::move(promise)]() mutable { promise.set_value(21); });
  const int from_promise = future.get();
  worker.join();

  std::future<int> async_result = std::async(std::launch::async, [] { return 21; });
  const int from_async = async_result.get();
  std::cout << "promise=" << from_promise << " async=" << from_async << '\n';
  return (from_promise == 21 && from_async == 21) ? 0 : 1;
}
