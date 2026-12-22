#ifndef TridentBoard_hpp
#define TridentBoard_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Processor.hpp"
#include "disk/DiskPack.hpp"
#include "microcode/Task.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"
#include "trident/TridentController.hpp"
#include "trident/TridentInputFunctions.hpp"
#include "trident/TridentOutputFunctions.hpp"


class TridentBoard {
private:
  TridentController      _controller;
  TridentOutputFunctions _outputFunctions;
  TridentInputFunctions  _inputFunctions;


public:
  static bool hasTask(Task task);

  TridentBoard(Scheduler* scheduler, PriorityEncoder* wakeups);

  void connectTo(Processor* processor);

  void loadPack(int drive, DiskPack* pack);

  void registerEvents();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
