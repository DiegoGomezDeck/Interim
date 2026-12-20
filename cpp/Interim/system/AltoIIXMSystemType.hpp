#ifndef AltoIIXMSystemType_hpp
#define AltoIIXMSystemType_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/SystemType.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"


class AltoIIXMSystemType : public SystemType {
public:
  MemoryInterface* newMemoryInterface(MainMemory* mainMemory) const;

  bool blocks(const MicroInstruction& instruction, Task task) const;

  bool clearsWAKEMRT(const MicroInstruction& instruction) const;

};


#endif
