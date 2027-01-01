#ifndef OrbitBoard_hpp
#define OrbitBoard_hpp

#include "cpu/PriorityEncoder.hpp"
#include "cpu/Processor.hpp"
#include "dover/ContrAltoScanLineTiming.hpp"
#include "dover/DoverEngine.hpp"
#include "dover/PageSink.hpp"
#include "dover/SheetObserver.hpp"
#include "dover/TTLROSAdapter.hpp"
#include "microcode/Task.hpp"
#include "orbit/JumperedROSCable.hpp"
#include "orbit/OrbitController.hpp"
#include "orbit/OrbitFunctions.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/Scheduler.hpp"


class OrbitBoard {
private:
  ContrAltoScanLineTiming _scanLineTiming;
  DoverEngine             _doverEngine;
  TTLROSAdapter           _rosAdapter;
  JumperedROSCable        _jumperedROSCable;
  OrbitController         _controller;
  OrbitFunctions          _functions;


public:
  static bool hasTask(Task task);

  OrbitBoard(Scheduler* scheduler, PriorityEncoder* wakeups);

  void connectTo(Processor* processor);

  void connectPageSink(PageSink* pageSink);

  void connectSheetObserver(SheetObserver* observer);

  bool isPrinting() const;

  void jumperROSCable();

  void registerEvents();

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
