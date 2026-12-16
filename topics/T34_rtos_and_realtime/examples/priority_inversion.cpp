#include <iostream>

enum class Task { Low, Mid, High };

struct Schedule {
  bool inheritance = false;
  Task ran_while_high_blocked = Task::Low;
};

Schedule simulate(bool inheritance) {
  bool low_holds = true;
  int low_work = 2;
  bool high_blocked = false;
  int low_priority = 1;
  const int mid_priority = 2;
  const int high_priority = 3;
  Schedule result;
  result.inheritance = inheritance;

  high_blocked = true;
  if (inheritance) {
    low_priority = high_priority;
  }

  if (high_blocked && mid_priority > low_priority) {
    result.ran_while_high_blocked = Task::Mid;
  } else if (low_holds && low_work > 0) {
    result.ran_while_high_blocked = Task::Low;
  }
  return result;
}

int main() {
  const Schedule inverted = simulate(false);
  const Schedule inherited = simulate(true);
  std::cout << "inverted=" << static_cast<int>(inverted.ran_while_high_blocked)
            << " inherited=" << static_cast<int>(inherited.ran_while_high_blocked) << '\n';
  return (inverted.ran_while_high_blocked == Task::Mid &&
          inherited.ran_while_high_blocked == Task::Low)
             ? 0
             : 1;
}
