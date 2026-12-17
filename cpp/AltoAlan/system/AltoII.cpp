#include "AltoII.hpp"

#include "cpu/Task.hpp"


AltoII::AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, IOArea* ioArea) :
  _audioDAC(ioArea),
  _mainMemory(&_audioDAC),
  _processor(microInstructionMemory, constantMemory, &_mainMemory),
  _scheduler(),
  _diskController(&_scheduler, _processor.priorityEncoder()),
  _ksecFunctions(&_diskController),
  _kwdFunctions(&_diskController),
  _ethernetController(&_scheduler, _processor.priorityEncoder(), DEFAULT_HOST_ADDRESS),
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

AltoII::AltoII(const MicroInstructionMemory* microInstructionMemory, const ConstantMemory* constantMemory, IOArea* ioArea, int hostAddress) :
  _audioDAC(ioArea),
  _mainMemory(&_audioDAC),
  _processor(microInstructionMemory, constantMemory, &_mainMemory),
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
  _diskController.reset();
  _ethernetController.reset();
  _displayController.reset();
}

Processor& AltoII::processor() {
  return _processor;
}

MainMemory& AltoII::mainMemory() {
  return _mainMemory;
}

const FrameBuffer& AltoII::frameBuffer() const {
  return _displayController.frameBuffer();
}

void AltoII::loadPack(DiskUnit unit, DiskPack* pack) {
  _diskController.loadPack(unit, pack);
}

void AltoII::connectMouse(Mouse* mouse) {
  _processor.connectMouse(mouse);
}

void AltoII::connectAudioSink(AudioSink* audioSink) {
  _audioDAC.connect(audioSink);
}

void AltoII::attachHostInterface(PacketEncapsulation* hostInterface) {
  _ethernetController.attachHostInterface(hostInterface);
}

void AltoII::cycle() {
  _processor.cycle();
  _scheduler.cycle();
}
