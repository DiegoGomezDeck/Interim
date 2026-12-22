#ifndef TridentMicroInstructionMemoryFake_hpp
#define TridentMicroInstructionMemoryFake_hpp

#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "disk/DiskFunctions.hpp"
#include "fakes/MicroWords.hpp"


class TridentMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5 = MicroWords::rsel(5) | MicroWords::f1(EmulatorFunctions::STARTF) | MicroWords::next(1);
  static const unsigned int TASK           = MicroWords::f1(SpecialFunction1::TASK) | MicroWords::next(1);
  static const int          KSEC_START     = 4;
  static const int          KSEC_BLOCK     = 030;
  static const unsigned int CLRSTAT        = MicroWords::f1(DiskFunctions::CLRSTAT) | MicroWords::next(KSEC_BLOCK);
  static const unsigned int BLOCK          = MicroWords::f1(SpecialFunction1::BLOCK) | MicroWords::next(1);

  const MicroInstruction _startf;
  const MicroInstruction _task;
  const MicroInstruction _clrstat;
  const MicroInstruction _block;
  const MicroInstruction _tridentOutput;

public:
  explicit TridentMicroInstructionMemoryFake(unsigned int tridentOutput) :
    _startf(STARTF_FROM_R5),
    _task(TASK),
    _clrstat(CLRSTAT),
    _block(BLOCK),
    _tridentOutput(tridentOutput)
  {
  }

  const MicroInstruction& read(int address) const override {
    if (address == 0) {
      return _startf;
    }
    if (address == KSEC_START) {
      return _clrstat;
    }
    if (address == KSEC_BLOCK) {
      return _block;
    }
    return address == 3 ? _tridentOutput : _task;
  }
};


#endif
