#ifndef TridentReadMicroInstructionMemoryFake_hpp
#define TridentReadMicroInstructionMemoryFake_hpp

#include "cpu/BusSource.hpp"
#include "cpu/EmulatorFunctions.hpp"
#include "cpu/MicroInstruction.hpp"
#include "cpu/MicroInstructionMemory.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "cpu/SpecialFunction2.hpp"
#include "disk/DiskFunctions.hpp"
#include "fakes/MicroWords.hpp"
#include "trident/TridentFunctions.hpp"


class TridentReadMicroInstructionMemoryFake : public MicroInstructionMemory {
private:
  static const unsigned int STARTF_FROM_R5     = MicroWords::rsel(5) | MicroWords::f1(EmulatorFunctions::STARTF) | MicroWords::next(1);
  static const unsigned int TASK               = MicroWords::f1(SpecialFunction1::TASK) | MicroWords::next(1);
  static const unsigned int CLRSTAT            = MicroWords::f1(DiskFunctions::CLRSTAT) | MicroWords::next(030);
  static const unsigned int BLOCK              = MicroWords::f1(SpecialFunction1::BLOCK) | MicroWords::next(1);
  static const unsigned int KTAG_FROM_R6       = MicroWords::rsel(6) | MicroWords::f2(TridentFunctions::KTAG) | MicroWords::next(5);
  static const unsigned int KDTA_FROM_R7       = MicroWords::rsel(7) | MicroWords::f2(TridentFunctions::KDTA) | MicroWords::next(6);
  static const unsigned int WAIT_AND_TASK      = MicroWords::f1(SpecialFunction1::TASK) | MicroWords::f2(TridentFunctions::WAIT) | MicroWords::next(6);
  static const unsigned int MAR_FROM_R10       = MicroWords::rsel(010) | MicroWords::f1(SpecialFunction1::LOAD_MAR) | MicroWords::next(020);
  static const unsigned int MD_FROM_KDTA_AT_20 = MicroWords::bs(BusSource::NONE) | MicroWords::f2(SpecialFunction2::LOAD_MD) | MicroWords::next(021);
  static const unsigned int MAR_FROM_R11       = MicroWords::rsel(011) | MicroWords::f1(SpecialFunction1::LOAD_MAR) | MicroWords::next(022);
  static const unsigned int MD_FROM_KDTA_AT_22 = MicroWords::bs(BusSource::NONE) | MicroWords::f2(SpecialFunction2::LOAD_MD) | MicroWords::next(023);
  static const unsigned int TASK_AT_23         = MicroWords::f1(SpecialFunction1::TASK) | MicroWords::next(023);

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
