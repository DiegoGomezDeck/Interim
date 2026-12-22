#ifndef OrbitMicroInstructionMemoryFake_hpp
#define OrbitMicroInstructionMemoryFake_hpp

#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "disk/DiskFunctions.hpp"
#include "fakes/MicroWords.hpp"


class OrbitMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5 = MicroWords::rsel(5) | MicroWords::f1(EmulatorFunctions::STARTF) | MicroWords::next(2);
  static const int          ORBIT_START    = 1;
  static const unsigned int NOP_AT_ORBIT   = MicroWords::next(ORBIT_START);
  static const unsigned int TASK           = MicroWords::f1(SpecialFunction1::TASK) | MicroWords::next(2);
  static const int          KSEC_START     = 4;
  static const int          KSEC_BLOCK     = 030;
  static const unsigned int CLRSTAT        = MicroWords::f1(DiskFunctions::CLRSTAT) | MicroWords::next(KSEC_BLOCK);
  static const unsigned int BLOCK          = MicroWords::f1(SpecialFunction1::BLOCK) | MicroWords::next(2);

  const MicroInstruction _startf;
  const MicroInstruction _orbit;
  const MicroInstruction _task;
  const MicroInstruction _clrstat;
  const MicroInstruction _block;

public:
  OrbitMicroInstructionMemoryFake() :
    _startf(STARTF_FROM_R5),
    _orbit(NOP_AT_ORBIT),
    _task(TASK),
    _clrstat(CLRSTAT),
    _block(BLOCK)
  {
  }

  const MicroInstruction& read(int address) const override {
    switch (address) {
      case 0:
        return _startf;
      case ORBIT_START:
        return _orbit;
      case KSEC_START:
        return _clrstat;
      case KSEC_BLOCK:
        return _block;
      default:
        return _task;
    }
  }
};


#endif
