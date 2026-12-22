#include "TaskActivity.hpp"

#include "microcode/Tasks.hpp"


TaskActivity::TaskActivity() {
  clear();
}

int TaskActivity::cycles(Task task) const {
  return _cycles[(int) task];
}

int TaskActivity::countedCycles() const {
  int counted = 0;
  for (int task = 0; task < Tasks::COUNT; task++) {
    counted += _cycles[task];
  }
  return counted;
}

void TaskActivity::countCycle(Task task) {
  _cycles[(int) task]++;
}

void TaskActivity::clear() {
  for (int task = 0; task < Tasks::COUNT; task++) {
    _cycles[task] = 0;
  }
}
