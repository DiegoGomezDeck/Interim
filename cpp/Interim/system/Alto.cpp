#include "Alto.hpp"


Alto::Alto(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards) :
  _microcode(proms, &system->microcodePROMs()),
  _constants(proms, &system->constantPROMs()),
  _dispatch(proms, &system->dispatchPROMChip()),
  _devices(system->newInputDevices()),
  _input(_devices),
  _utilityPort(_devices),
  _dac(&_utilityPort),
  _mainMemory(system->newMainMemory(&_dac)),
  _machine(&_microcode, &_constants, _mainMemory, &system->systemType(), controlMemory, &_dispatch, hostAddress, boards)
{
  _machine.connectMouse(_devices->mouse());
}

Alto::~Alto() {
  delete _mainMemory;
  delete _devices;
}

AltoHardware* Alto::machine() {
  return &_machine;
}

InputDevices* Alto::devices() {
  return _devices;
}

PacedInput* Alto::input() {
  return &_input;
}

const MainMemory* Alto::mainMemory() const {
  return _mainMemory;
}

const FrameBuffer& Alto::frameBuffer() const {
  return _machine.frameBuffer();
}

void Alto::connectHostInterface(PacketEncapsulation* hostInterface) {
  _machine.connectHostInterface(hostInterface);
}

void Alto::plugInto(EthernetTransceiver* transceiver) {
  _machine.connectTransceiver(transceiver);
}

void Alto::connectAudioSink(AudioSink* sink) {
  _dac.connect(sink, _machine.clock());
}

void Alto::plugIntoUtilityPort(UtilityPortDevice* device) {
  _utilityPort.plug(device, _machine.clock());
}

void Alto::connectPageSink(PageSink* pageSink) {
  _machine.connectPageSink(pageSink);
}

void Alto::connectSeekObserver(SeekObserver* observer) {
  _machine.connectSeekObserver(observer);
}

void Alto::connectSheetObserver(SheetObserver* observer) {
  _machine.connectSheetObserver(observer);
}

bool Alto::isPrinting() const {
  return _machine.isPrinting();
}

void Alto::loadPack(DiskUnit unit, DiskPack* pack) {
  _machine.loadPack(unit, pack);
}

void Alto::loadTridentPack(int drive, DiskPack* pack) {
  _machine.loadTridentPack(drive, pack);
}

void Alto::cycle() {
  run(ONE_CYCLE);
}

void Alto::run(int cycles) {
  _input.run(&_machine, cycles);
}

long long Alto::cycles() const {
  return _machine.clock()->cycles();
}

bool Alto::isHalted() const {
  return _machine.isHalted();
}

const std::string& Alto::haltReason() const {
  return _machine.haltReason();
}

void Alto::saveTo(SnapshotWriter* writer) const {
  writer->openSection("main memory");
  _mainMemory->saveTo(writer);
  writer->closeSection();
  writer->openSection("input devices");
  _devices->saveTo(writer);
  writer->closeSection();
  writer->openSection("paced input");
  _input.saveTo(writer);
  writer->closeSection();
  _machine.saveTo(writer);
}

void Alto::restoreFrom(SnapshotReader* reader) {
  reader->openSection("main memory");
  _mainMemory->restoreFrom(reader);
  reader->closeSection();
  reader->openSection("input devices");
  _devices->restoreFrom(reader);
  reader->closeSection();
  reader->openSection("paced input");
  _input.restoreFrom(reader);
  reader->closeSection();
  _machine.restoreFrom(reader);
}
