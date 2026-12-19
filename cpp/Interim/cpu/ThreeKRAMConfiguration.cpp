#include "ThreeKRAMConfiguration.hpp"


const Word16Field ThreeKRAMConfiguration::BANKSEL      = Word16Field(12, 2);
const Word16Field ThreeKRAMConfiguration::BUS_12_TO_14 = Word16Field( 1, 3);

MicroInstructionBank ThreeKRAMConfiguration::switchMode(MicroInstructionBank bank, int next) const {
  const bool next2 = (next & NEXT_2) != 0;
  if ((next & NEXT_1) == 0) {
    return switchModeWithNext1Clear(bank, next2);
  }
  return switchModeWithNext1Set(bank, next2);
}

MicroInstructionBank ThreeKRAMConfiguration::switchModeWithNext1Clear(MicroInstructionBank bank, bool next2) const {
  if (!next2) {
    return bank == MicroInstructionBank::ROM0 ? MicroInstructionBank::RAM0 : MicroInstructionBank::ROM0;
  }
  return bank == MicroInstructionBank::RAM2 ? MicroInstructionBank::RAM1 : MicroInstructionBank::RAM2;
}

MicroInstructionBank ThreeKRAMConfiguration::switchModeWithNext1Set(MicroInstructionBank bank, bool next2) const {
  if (bank == MicroInstructionBank::ROM0) {
    return next2 ? MicroInstructionBank::RAM0 : MicroInstructionBank::RAM1;
  }
  return bank == MicroInstructionBank::RAM0 ? MicroInstructionBank::RAM1 : MicroInstructionBank::RAM0;
}

int ThreeKRAMConfiguration::banksel(unsigned short aluOutput) const {
  return BANKSEL.extractFrom(aluOutput);
}

int ThreeKRAMConfiguration::sRegisterBank(unsigned short bus) const {
  return BUS_12_TO_14.extractFrom(bus);
}
