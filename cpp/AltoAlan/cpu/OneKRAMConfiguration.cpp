#include "OneKRAMConfiguration.hpp"


MicroInstructionBank OneKRAMConfiguration::switchMode(MicroInstructionBank bank, int next) const {
  return bank == MicroInstructionBank::ROM0 ? MicroInstructionBank::RAM0 : MicroInstructionBank::ROM0;
}
