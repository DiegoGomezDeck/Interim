#ifndef SystemType_hpp
#define SystemType_hpp

#include "cpu/MicroInstruction.hpp"
#include "memory/MainMemory.hpp"
#include "memory/MemoryInterface.hpp"
#include "microcode/Task.hpp"


class SystemType {
public:
  virtual ~SystemType() {
  }

  virtual MemoryInterface* newMemoryInterface(MainMemory* mainMemory) const = 0;

  virtual bool blocks(const MicroInstruction& instruction, Task task) const = 0;

  virtual bool clearsWAKEMRT(const MicroInstruction& instruction) const = 0;

};


#endif
