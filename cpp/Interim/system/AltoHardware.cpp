#include "AltoHardware.hpp"

#include "microcode/Task.hpp"


AltoHardware::AltoHardware(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, MainMemory* mainMemory, const SystemType* systemType, const ControlMemoryConfiguration* controlMemory, const DispatchMemory* dispatch, int hostAddress, const AltoBoards& boards) :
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
  _tridentBoard(&_scheduler, _processor.priorityEncoder()),
  _orbitBoard(&_scheduler, _processor.priorityEncoder()),
  _boards(boards)
{
  connectDevices();
  if (_boards.hasTrident()) {
    _tridentBoard.connectTo(&_processor);
  }
  if (_boards.hasOrbit()) {
    _orbitBoard.connectTo(&_processor);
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
  _diskController.registerEvents();
  _ethernetController.registerEvents();
  _displayController.registerEvents();
  _tridentBoard.registerEvents();
  _orbitBoard.registerEvents();
  _diskController.reset();
  _ethernetController.reset();
  _displayController.reset();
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

bool AltoHardware::lacksBoardOf(Task task) const {
  return (TridentBoard::hasTask(task) && !_boards.hasTrident()) || (OrbitBoard::hasTask(task) && !_boards.hasOrbit());
}

void AltoHardware::loadTridentPack(int drive, DiskPack* pack) {
  _tridentBoard.loadPack(drive, pack);
}

void AltoHardware::connectPageSink(PageSink* pageSink) {
  _orbitBoard.connectPageSink(pageSink);
}

void AltoHardware::connectSeekObserver(SeekObserver* observer) {
  _diskController.connect(observer);
}

void AltoHardware::connectSheetObserver(SheetObserver* observer) {
  _orbitBoard.connectSheetObserver(observer);
}

bool AltoHardware::isPrinting() const {
  return _orbitBoard.isPrinting();
}

void AltoHardware::jumperROSCable() {
  _orbitBoard.jumperROSCable();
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
  if (_processor.stoppedSystemClockThisCycle()) {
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
  writer->openSection("processor");
  _processor.saveTo(writer);
  writer->closeSection();
  writer->openSection("scheduler");
  _scheduler.saveTo(writer);
  writer->closeSection();
  writer->openSection("disk");
  _diskController.saveTo(writer);
  writer->closeSection();
  writer->openSection("Ethernet");
  _ethernetController.saveTo(writer);
  writer->closeSection();
  writer->openSection("display");
  _displayController.saveTo(writer);
  writer->closeSection();
  _tridentBoard.saveTo(writer);
  _orbitBoard.saveTo(writer);
}

void AltoHardware::restoreFrom(SnapshotReader* reader) {
  reader->openSection("processor");
  _processor.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("scheduler");
  _scheduler.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("disk");
  _diskController.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("Ethernet");
  _ethernetController.restoreFrom(reader);
  reader->closeSection();
  reader->openSection("display");
  _displayController.restoreFrom(reader);
  reader->closeSection();
  _tridentBoard.restoreFrom(reader);
  _orbitBoard.restoreFrom(reader);
}
