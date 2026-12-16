#include <iostream>
#include <memory>

struct Node {
  std::shared_ptr<Node> next;
  std::weak_ptr<Node> back;
  explicit Node(int id) : id(id) {}
  int id;
};

int main() {
  auto parent = std::make_shared<Node>(1);
  auto child = std::make_shared<Node>(2);
  parent->next = child;
  child->back = parent;

  const long parents = parent.use_count();
  const long children = child.use_count();
  std::shared_ptr<Node> locked = child->back.lock();
  const bool parent_alive = static_cast<bool>(locked);
  locked.reset();
  parent.reset();
  const bool expired = child->back.expired();
  child.reset();

  std::cout << "parents=" << parents << " children=" << children
            << " expired=" << expired << '\n';
  return (parent_alive && parents == 1 && children == 2 && expired) ? 0 : 1;
}
