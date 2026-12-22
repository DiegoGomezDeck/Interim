#include "TridentBoard.hpp"


bool TridentBoard::hasTask(Task task) {
  return task == Task::TRIDENT_OUTPUT || task == Task::TRIDENT_INPUT;
}

TridentBoard::TridentBoard(Scheduler* scheduler, PriorityEncoder* wakeups) :
  _controller(scheduler, wakeups),
  _outputFunctions(&_controller),
  _inputFunctions(&_controller)
{
}

void TridentBoard::connectTo(Processor* processor) {
  processor->connectRAMRelated(Task::TRIDENT_OUTPUT, &_outputFunctions);
  processor->connectRAMRelated(Task::TRIDENT_INPUT, &_inputFunctions);
  processor->connectSIOBoard(&_controller);
  _controller.reset();
}

void TridentBoard::loadPack(int drive, DiskPack* pack) {
  _controller.loadPack(drive, pack);
}

void TridentBoard::registerEvents() {
  _controller.registerEvents();
}

void TridentBoard::saveTo(SnapshotWriter* writer) const {
  writer->openSection("Trident");
  _controller.saveTo(writer);
  writer->closeSection();
}

void TridentBoard::restoreFrom(SnapshotReader* reader) {
  reader->openSection("Trident");
  _controller.restoreFrom(reader);
  reader->closeSection();
}
