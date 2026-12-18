#ifndef NOPMicroInstructionMemoryFake_hpp
#define NOPMicroInstructionMemoryFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"


class NOPMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  const MicroInstruction _nop;

public:
  NOPMicroInstructionMemoryFake() :
    _nop(0u)
  {
  }

  const MicroInstruction& read(int address) const override {
    return _nop;
  }

};


#endif
