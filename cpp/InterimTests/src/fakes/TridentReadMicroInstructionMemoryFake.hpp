#ifndef TridentReadMicroInstructionMemoryFake_hpp
#define TridentReadMicroInstructionMemoryFake_hpp

#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"


class TridentReadMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5     = 5u << 27 | 017u << 16 | 1u;
  static const unsigned int TASK               = 2u << 16 | 1u;
  static const unsigned int CLRSTAT            = 014u << 16 | 030u;
  static const unsigned int BLOCK              = 3u << 16 | 1u;
  static const unsigned int KTAG_FROM_R6       = 6u << 27 | 012u << 12 | 5u;
  static const unsigned int KDTA_FROM_R7       = 7u << 27 | 013u << 12 | 6u;
  static const unsigned int WAIT_AND_TASK      = 2u << 16 | 014u << 12 | 6u;
  static const unsigned int MAR_FROM_R10       = 010u << 27 | 1u << 16 | 020u;
  static const unsigned int MD_FROM_KDTA_AT_20 = 2u << 20 | 6u << 12 | 021u;
  static const unsigned int MAR_FROM_R11       = 011u << 27 | 1u << 16 | 022u;
  static const unsigned int MD_FROM_KDTA_AT_22 = 2u << 20 | 6u << 12 | 023u;
  static const unsigned int TASK_AT_23         = 2u << 16 | 023u;

  const MicroInstruction _startf;
  const MicroInstruction _task;
  const MicroInstruction _clrstat;
  const MicroInstruction _block;
  const MicroInstruction _ktag;
  const MicroInstruction _kdta;
  const MicroInstruction _waitAndTask;
  const MicroInstruction _marFromR10;
  const MicroInstruction _mdFromKDTAAt20;
  const MicroInstruction _marFromR11;
  const MicroInstruction _mdFromKDTAAt22;
  const MicroInstruction _taskAt23;

public:
  TridentReadMicroInstructionMemoryFake() :
  _startf(STARTF_FROM_R5),
  _task(TASK),
  _clrstat(CLRSTAT),
  _block(BLOCK),
  _ktag(KTAG_FROM_R6),
  _kdta(KDTA_FROM_R7),
  _waitAndTask(WAIT_AND_TASK),
  _marFromR10(MAR_FROM_R10),
  _mdFromKDTAAt20(MD_FROM_KDTA_AT_20),
  _marFromR11(MAR_FROM_R11),
  _mdFromKDTAAt22(MD_FROM_KDTA_AT_22),
  _taskAt23(TASK_AT_23)
  {
  }

  const MicroInstruction& read(int address) const override {
    switch (address) {
      case 0:   return _startf;
      case 3:   return _ktag;
      case 4:   return _clrstat;
      case 5:   return _kdta;
      case 6:   return _waitAndTask;
      case 017: return _marFromR10;
      case 020: return _mdFromKDTAAt20;
      case 021: return _marFromR11;
      case 022: return _mdFromKDTAAt22;
      case 023: return _taskAt23;
      case 030: return _block;
      default:  return _task;
    }
  }
};


#endif
