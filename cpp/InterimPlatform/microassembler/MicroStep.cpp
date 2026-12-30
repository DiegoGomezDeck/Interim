#include "MicroStep.hpp"


MicroStep::MicroStep(int line, Task task, bool startsTask, const MicroInstructionParser& parser) :
  _line(line),
  _task(task),
  _startsTask(startsTask),
  _targets(parser.targets()),
  _draft(parser.draft()),
  _branches(parser.branches())
{
}

int MicroStep::line() const {
  return _line;
}

Task MicroStep::task() const {
  return _task;
}

bool MicroStep::startsTask() const {
  return _startsTask;
}

const std::vector<std::string>& MicroStep::targets() const {
  return _targets;
}

bool MicroStep::hasTwoTargets() const {
  return _targets.size() == 2;
}

const MicroInstructionDraft& MicroStep::draft() const {
  return _draft;
}

bool MicroStep::branches() const {
  return _branches;
}
