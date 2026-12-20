#include "PriorityEncoder.hpp"

#include <stdexcept>


PriorityEncoder::PriorityEncoder() {
  for (int task = 0; task < TASK_COUNT; task++) {
    _wakeup[task] = false;
  }
  _wakeup[(int) Task::EMULATOR] = true;
}

void PriorityEncoder::assertWakeup(Task task) {
  _wakeup[(int) task] = true;
}

void PriorityEncoder::removeWakeup(Task task) {
  if (task == Task::EMULATOR) {
    throw std::logic_error("the emulator task is always requesting wakeup");
  }
  _wakeup[(int) task] = false;
}

bool PriorityEncoder::hasWakeup(Task task) const {
  return _wakeup[(int) task];
}

Task PriorityEncoder::highestPriorityTask() const {
  int task = TASK_COUNT - 1;
  while (!_wakeup[task]) {
    task--;
  }
  return (Task) task;
}

void PriorityEncoder::saveTo(SnapshotWriter* writer) const {
  for (int task = 0; task < TASK_COUNT; task++) {
    writer->writeBool(_wakeup[task]);
  }
}

void PriorityEncoder::restoreFrom(SnapshotReader* reader) {
  for (int task = 0; task < TASK_COUNT; task++) {
    _wakeup[task] = reader->readBool();
  }
}
