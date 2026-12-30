#ifndef MicroStep_hpp
#define MicroStep_hpp

#include "microassembler/MicroInstructionParser.hpp"
#include "microcode/Task.hpp"

#include <string>
#include <vector>


class MicroStep {
private:
  const int                      _line;
  const Task                     _task;
  const bool                     _startsTask;
  const std::vector<std::string> _targets;
  const MicroInstructionDraft    _draft;
  const bool                     _branches;

public:
  MicroStep(int line, Task task, bool startsTask, const MicroInstructionParser& parser);

  int line() const;

  Task task() const;

  bool startsTask() const;

  const std::vector<std::string>& targets() const;

  bool hasTwoTargets() const;

  const MicroInstructionDraft& draft() const;

  bool branches() const;

};


#endif
