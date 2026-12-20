#ifndef AltoISystemType_hpp
#define AltoISystemType_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/SystemType.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"


class AltoISystemType : public SystemType {
public:
  MemoryInterface* newMemoryInterface(MainMemory* mainMemory) const;

  bool blocks(const MicroInstruction& instruction, Task task) const;

  bool clearsWAKEMRT(const MicroInstruction& instruction) const;

};


#endif
