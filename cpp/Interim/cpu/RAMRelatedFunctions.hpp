#ifndef RAMRelatedFunctions_hpp
#define RAMRelatedFunctions_hpp

#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionBanks.hpp"
#include "cpu/SpecialFunction1.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class RAMRelatedFunctions {
private:
  ControlRAM* const            _controlRAM;
  MicroInstructionBanks* const _microInstructionBanks;
  bool                         _switchesMode;
  bool                         _writesRAM;
  bool                         _readsRAM;
  bool                         _stopsSystemClock;
  bool                         _spentSystemClockStop;

  void stopSystemClock();

public:
  static const SpecialFunction1 SWMODE = SpecialFunction1::TASK_SPECIFIC_10;
  static const SpecialFunction1 WRTRAM = SpecialFunction1::TASK_SPECIFIC_11;
  static const SpecialFunction1 RDRAM  = SpecialFunction1::TASK_SPECIFIC_12;
  static const SpecialFunction1 RMR    = SpecialFunction1::TASK_SPECIFIC_13;

  RAMRelatedFunctions(ControlRAM* controlRAM, MicroInstructionBanks* microInstructionBanks);

  static bool isRAMRelated(SpecialFunction1 f1);

  void executeF1(SpecialFunction1 f1, unsigned short aluOutput);

  bool stopsSystemClock() const;

  bool takesSystemClockStop();

  bool spendsSystemClockStopInMemoryWait();

  bool accessesUndefinedBank() const;

  void completeSWMODE(Task task, int next);

  unsigned short completeRDRAM(unsigned short bus, int mpc);

  void completeWRTRAM(unsigned short m, unsigned short aluOutput);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
