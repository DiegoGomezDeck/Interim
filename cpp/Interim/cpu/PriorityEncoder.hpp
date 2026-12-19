#ifndef PriorityEncoder_hpp
#define PriorityEncoder_hpp

#include "microcode/Task.hpp"


class PriorityEncoder {
public:
  static const int TASK_COUNT = 16;

private:
  bool _wakeup[TASK_COUNT];

public:
  PriorityEncoder();

  void assertWakeup(Task task);

  void removeWakeup(Task task);

  bool hasWakeup(Task task) const;

  Task highestPriorityTask() const;

};


#endif
