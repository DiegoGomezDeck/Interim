#ifndef TridentMicroInstructionMemoryFake_hpp
#define TridentMicroInstructionMemoryFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"


class TridentMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5 = 5u << 27 | 017u << 16 | 1u;
  static const unsigned int TASK           = 2u << 16 | 1u;
  static const int          KSEC_START     = 4;
  static const int          KSEC_BLOCK     = 030;
  static const unsigned int CLRSTAT        = 014u << 16 | (unsigned int) KSEC_BLOCK;
  static const unsigned int BLOCK          = 3u << 16 | 1u;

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
