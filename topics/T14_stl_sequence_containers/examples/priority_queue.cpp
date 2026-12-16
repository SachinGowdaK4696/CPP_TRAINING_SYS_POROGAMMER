#include <iostream>
#include <queue>

int main() {
  std::priority_queue<int> queue;
  queue.push(1);
  queue.push(3);
  queue.push(2);
  const int first = queue.top();
  queue.pop();
  const int second = queue.top();
  queue.pop();
  const int third = queue.top();
  queue.pop();
  std::cout << first << ' ' << second << ' ' << third << '\n';
  return (queue.empty() && first == 3 && second == 2 && third == 1) ? 0 : 1;
}
