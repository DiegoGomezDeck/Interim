#include "AltoII.hpp"

#include "cpu/Task.hpp"


AltoII::AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, IOArea* ioArea) :
  _mainMemory(ioArea),
  _processor(microInstructionMemory, constantMemory, &_mainMemory),
  _scheduler(),
  _diskController(&_scheduler, _processor.priorityEncoder()),
  _ksecFunctions(&_diskController),
  _kwdFunctions(&_diskController),
  _ethernetController(&_scheduler, _processor.priorityEncoder(), HOST_ADDRESS),
  _ethernetFunctions(&_ethernetController)
{
  _processor.connectEthernet(&_ethernetController);
  _processor.connect(Task::KSEC, &_ksecFunctions);
  _processor.connect(Task::KWD, &_kwdFunctions);
  _processor.connect(Task::ETHER, &_ethernetFunctions);
  _diskController.reset();
  _ethernetController.reset();
}

Processor& AltoII::processor() {
  return _processor;
}

const MainMemory& AltoII::mainMemory() const {
  return _mainMemory;
}

void AltoII::loadPack(int drive, DiskPack* pack) {
  _diskController.loadPack(drive, pack);
}

void AltoII::cycle() {
  _processor.cycle();
  _scheduler.cycle();
}
