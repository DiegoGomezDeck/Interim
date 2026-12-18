#ifndef ThreeKRAMConfiguration_hpp
#define ThreeKRAMConfiguration_hpp

#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/MicroInstructionBank.hpp"


class ThreeKRAMConfiguration : public ControlMemoryConfiguration {
private:
  static const int NEXT_1 = 0400;
  static const int NEXT_2 = 0200;

  MicroInstructionBank switchModeWithNext1Clear(MicroInstructionBank bank, bool next2) const;

  MicroInstructionBank switchModeWithNext1Set(MicroInstructionBank bank, bool next2) const;

public:
  MicroInstructionBank switchMode(MicroInstructionBank bank, int next) const;

};


#endif
