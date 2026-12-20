#ifndef MainMemory_hpp
#define MainMemory_hpp

#include "memory/PARTWakeup.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MainMemory {
public:
  virtual ~MainMemory() {
  }

  virtual unsigned short read(int address, Task task, bool extended) const = 0;

  virtual void write(int address, unsigned short word, Task task, bool extended) = 0;

  virtual void bootstrap() = 0;

  virtual void reference(int address, Task task, bool extended, bool refresh) = 0;

  virtual void clockWAKEPART() = 0;

  virtual void connectPARTWakeup(PARTWakeup* wakeup) = 0;

  virtual void saveTo(SnapshotWriter* writer) const = 0;

  virtual void restoreFrom(SnapshotReader* reader) = 0;

};


#endif
