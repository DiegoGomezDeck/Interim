#ifndef PriorityEncoder_hpp
#define PriorityEncoder_hpp

#include "microcode/Task.hpp"
#include "microcode/Tasks.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class PriorityEncoder {
private:
  bool _wakeup[Tasks::COUNT];

public:
  PriorityEncoder();

  void assertWakeup(Task task);

  void removeWakeup(Task task);

  bool hasWakeup(Task task) const;

  Task highestPriorityTask() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
