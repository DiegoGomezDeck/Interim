#include "InterimSession.hpp"


InterimSession::InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards, InterimSessionHost* host) :
  _powered(proms, system, controlMemory, hostAddress, boards),
  _noCable(),
  _cable(&_noCable),
  _printTray(host),
  _host(host),
  _haltedAtFrameStart(false),
  _frameStartMillis(0)
{
  _powered.alto()->connectPageSink(&_printTray);
}

AltoHardware* InterimSession::machine() {
  return _powered.alto()->machine();
}

void InterimSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _powered.loadPack(unit, pack);
}

void InterimSession::loadTridentPack(int drive, DiskPack* pack) {
  _powered.loadTridentPack(drive, pack);
}

void InterimSession::connectAudioSink(AudioSink* sink) {
  _powered.connectAudioSink(sink);
}

void InterimSession::plugLoudspeaker() {
  _powered.plugLoudspeaker();
}

void InterimSession::plugIntoCable(EthernetCable* cable) {
  _cable = cable;
  _powered.alto()->connectHostInterface(cable);
}

const PrintTray& InterimSession::printTray() const {
  return _printTray;
}

const AltoScreen* InterimSession::screen() const {
  return _powered.screen();
}

PacedInput* InterimSession::input() {
  return _powered.alto()->input();
}

HostPointer* InterimSession::pointer() {
  return _powered.pointer();
}

void InterimSession::step() {
  startFrame(_host->nowMillis());
  _powered.alto()->run(_powered.pacer()->cyclesFor(_frameStartMillis));
  endFrame();
}

void InterimSession::startFrame(double startMillis) {
  _haltedAtFrameStart = _powered.alto()->isHalted();
  _frameStartMillis   = startMillis;
  _powered.mouseFollower()->step();
  _cable->receivePending();
}

void InterimSession::plugInto(EthernetTransceiver* transceiver) {
  _powered.alto()->plugInto(transceiver);
}

void InterimSession::cycle() {
  _powered.alto()->cycle();
}

void InterimSession::endFrame() {
  _host->showFrame();
  measureSpeed(_frameStartMillis);
  _host->showActivity(*_powered.activity(), _powered.alto()->isHalted());
  _powered.activity()->startFrame();
  showHaltOnce(_haltedAtFrameStart);
}

void InterimSession::measureSpeed(double startMillis) {
  if (_powered.speedMeter()->frameRan(_powered.alto()->cycles(), startMillis, _host->nowMillis())) {
    _host->showSpeed(_powered.speedMeter()->speed());
  }
}

void InterimSession::showHaltOnce(bool wasHalted) {
  if (!wasHalted && _powered.alto()->isHalted()) {
    _host->showHalt(_powered.alto()->haltReason(), _powered.alto()->cycles());
  }
}

long long InterimSession::cycles() const {
  return _powered.alto()->cycles();
}

bool InterimSession::isHalted() const {
  return _powered.alto()->isHalted();
}

const std::string& InterimSession::haltReason() const {
  return _powered.alto()->haltReason();
}

void InterimSession::saveTo(SnapshotWriter* writer) const {
  _powered.alto()->saveTo(writer);
}

void InterimSession::restoreFrom(SnapshotReader* reader) {
  _powered.alto()->restoreFrom(reader);
  _powered.alto()->input()->pacer()->releaseAll();
  _powered.activity()->startFrame();
}
