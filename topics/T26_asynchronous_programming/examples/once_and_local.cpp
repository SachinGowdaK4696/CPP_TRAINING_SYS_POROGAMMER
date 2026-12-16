#include <iostream>
#include <mutex>
#include <thread>

int main() {
  std::once_flag flag;
  int inited = 0;
  auto init = [&] { ++inited; };
  std::call_once(flag, init);
  std::call_once(flag, init);

  thread_local int local_id = 0;
  local_id = 1;
  int seen = 0;
  std::thread other([&seen] {
    thread_local int local_id = 0;
    local_id = 2;
    seen = local_id;
  });
  other.join();
  std::cout << "inited=" << inited << " main=" << local_id << " other=" << seen << '\n';
  return (inited == 1 && local_id == 1 && seen == 2) ? 0 : 1;
}
