#include "AltoII.hpp"

#include "microcode/Task.hpp"


AltoII::AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory, int hostAddress) :
  _mainMemory(mainMemory),
  _processor(microInstructionMemory, constantMemory, mainMemory),
  _scheduler(),
  _diskController(&_scheduler, _processor.priorityEncoder()),
  _ksecFunctions(&_diskController),
  _kwdFunctions(&_diskController),
  _ethernetController(&_scheduler, _processor.priorityEncoder(), hostAddress),
  _ethernetFunctions(&_ethernetController),
  _displayController(&_scheduler, _processor.priorityEncoder()),
  _dwtFunctions(&_displayController),
  _dhtFunctions(&_displayController),
  _dvtFunctions(&_displayController),
  _curtFunctions(&_displayController),
  _mrtFunctions(&_displayController)
{
  connectDevices();
}

void AltoII::connectDevices() {
  _processor.connectEthernet(&_ethernetController);
  _processor.connect(Task::KSEC, &_ksecFunctions);
  _processor.connect(Task::KWD, &_kwdFunctions);
  _processor.connect(Task::ETHER, &_ethernetFunctions);
  _processor.connect(Task::DWT, &_dwtFunctions);
  _processor.connect(Task::DHT, &_dhtFunctions);
  _processor.connect(Task::DVT, &_dvtFunctions);
  _processor.connect(Task::CURT, &_curtFunctions);
  _processor.connect(Task::MRT, &_mrtFunctions);
  _displayController.connectMRTWakeupObserver(_ethernetController.mrtWakeupObserver());
  _diskController.reset();
  _ethernetController.reset();
  _displayController.reset();
}

void AltoII::configureControlMemory(const ControlMemoryConfiguration* configuration) {
  _processor.configureControlMemory(configuration);
}

void AltoII::configureSystemType(const SystemType* systemType) {
  _processor.configureSystemType(systemType);
}

const Processor& AltoII::processor() const {
  return _processor;
}

Registers& AltoII::loadableRegisters() {
  return _processor.loadableRegisters();
}

const MainMemory& AltoII::mainMemory() const {
  return *_mainMemory;
}

const FrameBuffer& AltoII::frameBuffer() const {
  return _displayController.frameBuffer();
}

const CycleClock* AltoII::clock() const {
  return &_scheduler;
}

void AltoII::loadPack(DiskUnit unit, DiskPack* pack) {
  _diskController.loadPack(unit, pack);
}

TaskSpecificFunctions* AltoII::taskSpecificFunctions(Task task) const {
  return _processor.taskSpecificFunctions(task);
}

void AltoII::connect(Task task, TaskSpecificFunctions* functions) {
  _processor.connect(task, functions);
}

void AltoII::configureDispatchPROM(const DispatchMemory* dispatch) {
  _processor.configureDispatchPROM(dispatch);
}

void AltoII::connectMouse(Mouse* mouse) {
  _processor.connectMouse(mouse);
}

void AltoII::connectClockStopObserver(ClockStopObserver* observer) {
  _processor.connectClockStopObserver(observer);
}

void AltoII::connectHostInterface(PacketEncapsulation* hostInterface) {
  _ethernetController.connectHostInterface(hostInterface);
}

void AltoII::cycle() {
  _processor.cycle();
  _scheduler.cycle();
}
