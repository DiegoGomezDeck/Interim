#include "OneKRAMConfiguration.hpp"


MicroInstructionBank OneKRAMConfiguration::switchMode(MicroInstructionBank bank, int next) const {
  return bank == MicroInstructionBank::ROM0 ? MicroInstructionBank::RAM0 : MicroInstructionBank::ROM0;
}

int OneKRAMConfiguration::banksel(unsigned short aluOutput) const {
  return 0;
}

int OneKRAMConfiguration::sRegisterBank(unsigned short bus) const {
  return 0;
}
