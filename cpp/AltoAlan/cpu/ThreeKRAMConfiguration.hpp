#ifndef ThreeKRAMConfiguration_hpp
#define ThreeKRAMConfiguration_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstructionBank.hpp"
#include "words/Word16Field.hpp"


class ThreeKRAMConfiguration : public ControlMemoryConfiguration {
private:
  static const int         NEXT_1 = 0400;
  static const int         NEXT_2 = 0200;
  static const Word16Field BANKSEL;

  MicroInstructionBank switchModeWithNext1Clear(MicroInstructionBank bank, bool next2) const;

  MicroInstructionBank switchModeWithNext1Set(MicroInstructionBank bank, bool next2) const;

public:
  MicroInstructionBank switchMode(MicroInstructionBank bank, int next) const;

  int banksel(unsigned short aluOutput) const;

};


#endif
