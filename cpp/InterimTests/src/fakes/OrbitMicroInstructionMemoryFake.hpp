#ifndef OrbitMicroInstructionMemoryFake_hpp
#define OrbitMicroInstructionMemoryFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"


class OrbitMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5 = 5u << 27 | 017u << 16 | 2u;
  static const int          ORBIT_START    = 1;
  static const unsigned int NOP_AT_ORBIT   = 1u;
  static const unsigned int TASK           = 2u << 16 | 2u;
  static const int          KSEC_START     = 4;
  static const int          KSEC_BLOCK     = 030;
  static const unsigned int CLRSTAT        = 014u << 16 | (unsigned int) KSEC_BLOCK;
  static const unsigned int BLOCK          = 3u << 16 | 2u;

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
