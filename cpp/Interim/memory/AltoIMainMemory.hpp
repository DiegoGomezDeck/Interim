#ifndef AltoIMainMemory_hpp
#define AltoIMainMemory_hpp

#include "memory/IOArea.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryMap.hpp"
#include "memory/PARTWakeup.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class AltoIMainMemory : public MainMemory {
private:
  IOArea* const  _ioArea;
  unsigned short _words[MemoryMap::FIRST_IO_ADDRESS];

public:
  explicit AltoIMainMemory(IOArea* ioArea);

  unsigned short read(int address) const;

  void write(int address, unsigned short word);

  unsigned short read(int address, Task task, bool extended) const;

  void write(int address, unsigned short word, Task task, bool extended);

  void bootstrap();

  void reference(int address, Task task, bool extended, bool refresh);

  void clockWAKEPART();

  void connectPARTWakeup(PARTWakeup* wakeup);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
