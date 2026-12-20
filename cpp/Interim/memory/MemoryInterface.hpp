#ifndef MemoryInterface_hpp
#define MemoryInterface_hpp

#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class MemoryInterface {
public:
  virtual ~MemoryInterface() {
  }

  virtual unsigned short mar() const = 0;

  virtual bool isReadyForMAR() const = 0;

  virtual bool isReadyForReadMD() const = 0;

  virtual bool isReadyForLoadMD() const = 0;

  virtual void loadMAR(unsigned short address, Task task, bool extended, bool refresh) = 0;

  virtual void cycle() = 0;

  virtual unsigned short readMD() = 0;

  virtual void loadMD(unsigned short word) = 0;

  virtual void saveTo(SnapshotWriter* writer) const = 0;

  virtual void restoreFrom(SnapshotReader* reader) = 0;

};


#endif
