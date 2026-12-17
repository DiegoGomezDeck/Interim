#ifndef MicroInstructionMemory_hpp
#define MicroInstructionMemory_hpp

#include "cpu/MicroInstruction.hpp"


class MicroInstructionMemory {
public:
  virtual ~MicroInstructionMemory() {
  }

  virtual const MicroInstruction& read(int address) const = 0;

};


#endif
