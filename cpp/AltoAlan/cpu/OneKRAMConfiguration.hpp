#ifndef OneKRAMConfiguration_hpp
#define OneKRAMConfiguration_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstructionBank.hpp"


class OneKRAMConfiguration : public ControlMemoryConfiguration {
public:
  MicroInstructionBank switchMode(MicroInstructionBank bank, int next) const;

  int banksel(unsigned short aluOutput) const;

  int sRegisterBank(unsigned short bus) const;

};


#endif
