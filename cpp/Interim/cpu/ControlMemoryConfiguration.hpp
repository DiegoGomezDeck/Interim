#ifndef ControlMemoryConfiguration_hpp
#define ControlMemoryConfiguration_hpp

#include "cpu/MicroInstructionBank.hpp"


class ControlMemoryConfiguration {
public:
  virtual ~ControlMemoryConfiguration() {
  }

  virtual MicroInstructionBank switchMode(MicroInstructionBank bank, int next) const = 0;

  virtual int banksel(unsigned short aluOutput) const = 0;

  virtual int sRegisterBank(unsigned short bus) const = 0;

};


#endif
