#ifndef TaskActivity_hpp
#define TaskActivity_hpp

#include "cpu/PriorityEncoder.hpp"
#include "microcode/Task.hpp"


class TaskActivity {
private:
  int _cycles[PriorityEncoder::TASK_COUNT];

public:
  TaskActivity();

  int cycles(Task task) const;

  int countedCycles() const;

  void countCycle(Task task);

  void clear();

};


#endif
