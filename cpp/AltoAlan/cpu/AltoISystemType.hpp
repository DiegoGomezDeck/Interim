#ifndef AltoISystemType_hpp
#define AltoISystemType_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/SystemType.hpp"
#include "cpu/Task.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"


class AltoISystemType : public SystemType {
private:
  static const int R37 = 037;

  static bool refreshes(const MicroInstruction& instruction, Task task);

public:
  MemoryInterface* newMemoryInterface(MainMemory* mainMemory) const;

  bool blocks(const MicroInstruction& instruction, Task task) const;

};


#endif
