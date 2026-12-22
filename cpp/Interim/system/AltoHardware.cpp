#include "AltoHardware.hpp"

#include "microcode/Task.hpp"


AltoHardware::AltoHardware(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory, const SystemType* systemType, const ControlMemoryConfiguration* controlMemory, const DispatchMemory* dispatch, int hostAddress, bool tridentBoard) :
  _mainMemory(mainMemory),
  _processor(microInstructionMemory, constantMemory, mainMemory, systemType, controlMemory, dispatch),
  _partFunctions(_processor.priorityEncoder()),
  _partWakeup(_processor.priorityEncoder()),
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
  _mrtFunctions(&_displayController),
  _tridentController(&_scheduler, _processor.priorityEncoder()),
  _tridentOutputFunctions(&_tridentController),
  _tridentInputFunctions(&_tridentController),
  _scanLineTiming(),
  _doverEngine(),
  _rosAdapter(&_doverEngine, &_scheduler, &_scanLineTiming),
  _jumperedROSCable(),
  _orbitController(&_scheduler, _processor.priorityEncoder(), &_rosAdapter),
  _orbitFunctions(&_orbitController),
  _events(),
  _tridentBoard(tridentBoard)
{
  connectDevices();
  if (_tridentBoard) {
    connectTridentBoard();
  }
}

void AltoHardware::connectDevices() {
  _processor.connectEthernet(&_ethernetController);
  _processor.connect(Task::KSEC, &_ksecFunctions);
  _processor.connect(Task::KWD, &_kwdFunctions);
  _processor.connect(Task::ETHER, &_ethernetFunctions);
  _processor.connect(Task::DWT, &_dwtFunctions);
  _processor.connect(Task::DHT, &_dhtFunctions);
  _processor.connect(Task::DVT, &_dvtFunctions);
  _processor.connect(Task::CURT, &_curtFunctions);
  _processor.connect(Task::MRT, &_mrtFunctions);
  _processor.connect(Task::PART, &_partFunctions);
  _mainMemory->connectPARTWakeup(&_partWakeup);
  _displayController.connectMRTWakeupObserver(_ethernetController.mrtWakeupObserver());
  _diskController.addEventsTo(&_events);
  _ethernetController.addEventsTo(&_events);
  _displayController.addEventsTo(&_events);
  _tridentController.addEventsTo(&_events);
  _orbitController.addEventsTo(&_events);
  _rosAdapter.addEventsTo(&_events);
  _diskController.reset();
  _ethernetController.reset();
  _displayController.reset();
}

void AltoHardware::connectTridentBoard() {
  _processor.connectRAMRelated(Task::TRIDENT_OUTPUT, &_tridentOutputFunctions);
  _processor.connectRAMRelated(Task::TRIDENT_INPUT, &_tridentInputFunctions);
  _processor.connectSIOBoard(&_tridentController);
  _tridentController.reset();
}

const Processor& AltoHardware::processor() const {
  return _processor;
}

Registers& AltoHardware::loadableRegisters() {
  return _processor.loadableRegisters();
}

const MainMemory& AltoHardware::mainMemory() const {
  return *_mainMemory;
}

const FrameBuffer& AltoHardware::frameBuffer() const {
  return _displayController.frameBuffer();
}

const CycleClock* AltoHardware::clock() const {
  return &_scheduler;
}

void AltoHardware::loadPack(DiskUnit unit, DiskPack* pack) {
  _diskController.loadPack(unit, pack);
}

bool AltoHardware::hasTridentBoard() const {
  return _tridentBoard;
}

void AltoHardware::loadTridentPack(int drive, DiskPack* pack) {
  _tridentController.loadPack(drive, pack);
}

void AltoHardware::connectOrbit() {
  _processor.connectRAMRelated(Task::ORBIT, &_orbitFunctions);
  _processor.connectSIOBoard(&_orbitController);
  _rosAdapter.connect(_orbitController.eip());
  _orbitController.reset();
}

void AltoHardware::connectPageSink(PageSink* pageSink) {
  _doverEngine.connect(pageSink);
}

void AltoHardware::jumperROSCable() {
  _orbitController.connectROS(&_jumperedROSCable);
}

TaskSpecificFunctions* AltoHardware::taskSpecificFunctions(Task task) const {
  return _processor.taskSpecificFunctions(task);
}

void AltoHardware::connect(Task task, TaskSpecificFunctions* functions) {
  _processor.connect(task, functions);
}

void AltoHardware::connectMouse(Mouse* mouse) {
  _processor.connectMouse(mouse);
}

void AltoHardware::connectClockStopObserver(ClockStopObserver* observer) {
  _processor.connectClockStopObserver(observer);
}

void AltoHardware::connectHostInterface(PacketEncapsulation* hostInterface) {
  _ethernetController.connectHostInterface(hostInterface);
}

void AltoHardware::connectTransceiver(EthernetTransceiver* transceiver) {
  _ethernetController.connectTransceiver(transceiver);
}

bool AltoHardware::isHalted() const {
  return _processor.isHalted();
}

const std::string& AltoHardware::haltReason() const {
  return _processor.haltReason();
}

void AltoHardware::cycle() {
  if (isHalted()) {
    return;
  }
  _processor.cycle();
  if (_processor.stopsSystemClock()) {
    _diskController.stopKSYSCLK();
  }
  if (!isHalted()) {
    _scheduler.cycle();
  }
}

void AltoHardware::run(int cycles) {
  for (int ran = 0; ran < cycles && !isHalted(); ran++) {
    cycle();
  }
}

void AltoHardware::saveTo(SnapshotWriter* writer) const {
  _processor.saveTo(writer);
  _scheduler.saveTo(writer, &_events);
  _diskController.saveTo(writer);
  _ethernetController.saveTo(writer);
  _displayController.saveTo(writer);
  _tridentController.saveTo(writer);
  _orbitController.saveTo(writer);
  _rosAdapter.saveTo(writer);
  _doverEngine.saveTo(writer);
}

void AltoHardware::restoreFrom(SnapshotReader* reader) {
  _processor.restoreFrom(reader);
  _scheduler.restoreFrom(reader, &_events);
  _diskController.restoreFrom(reader);
  _ethernetController.restoreFrom(reader);
  _displayController.restoreFrom(reader);
  _tridentController.restoreFrom(reader);
  _orbitController.restoreFrom(reader);
  _rosAdapter.restoreFrom(reader);
  _doverEngine.restoreFrom(reader);
}
