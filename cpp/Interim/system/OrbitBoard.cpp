#include "OrbitBoard.hpp"


bool OrbitBoard::hasTask(Task task) {
  return task == Task::ORBIT;
}

OrbitBoard::OrbitBoard(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _scanLineTiming(),
  _doverEngine(),
  _rosAdapter(&_doverEngine, scheduler, &_scanLineTiming),
  _jumperedROSCable(),
  _controller(scheduler, wakeups, &_rosAdapter),
  _functions(&_controller)
{
}

void OrbitBoard::connectTo(Processor* processor) {
  processor->connectRAMRelated(Task::ORBIT, &_functions);
  processor->connectSIOBoard(&_controller);
  _rosAdapter.connect(_controller.eip());
  _rosAdapter.reset();
  _controller.reset();
}

void OrbitBoard::connectPageSink(PageSink* pageSink) {
  _doverEngine.connect(pageSink);
}

void OrbitBoard::connectSheetObserver(SheetObserver* observer) {
  _rosAdapter.connect(observer);
}

bool OrbitBoard::isPrinting() const {
  return _rosAdapter.isPrinting();
}

void OrbitBoard::jumperROSCable() {
  _controller.connectROS(&_jumperedROSCable);
}

void OrbitBoard::registerEvents() {
  _controller.registerEvents();
  _rosAdapter.registerEvents();
}

void OrbitBoard::saveTo(SnapshotWriter* writer) const {
  writer->openSection("Orbit");
  _controller.saveTo(writer);
  writer->closeSection();
  writer->openSection("ROS adapter");
  _rosAdapter.saveTo(writer);
  writer->closeSection();
  writer->openSection("Dover");
  _doverEngine.saveTo(writer);
  writer->closeSection();
}

void OrbitBoard::restoreFrom(SnapshotReader* reader) {
  reader->openSection("Orbit");
  _controller.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("ROS adapter");
  _rosAdapter.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("Dover");
  _doverEngine.restoreFrom(reader);
  reader->closeSection();
}
