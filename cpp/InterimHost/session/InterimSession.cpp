#include "InterimSession.hpp"


static const double ONE_SECOND_MILLIS = 1000;

InterimSession::InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, const AltoBoards& boards, InterimSessionHost* host) :
  _alto(proms, system, controlMemory, hostAddress, boards),
  _mouseLocation(_alto.mainMemory()),
  _screen(&_alto.frameBuffer()),
  _activity(_alto.machine()),
  _loudspeaker(),
  _pacer(),
  _mouseFollower(&_mouseLocation, _alto.input()),
  _pointer(&_mouseLocation, &_mouseFollower, _screen.width(), _screen.height()),
  _speedMeter(ONE_SECOND_MILLIS),
  _noCable(),
  _cable(&_noCable),
  _printTray(host),
  _host(host),
  _haltedAtFrameStart(false),
  _frameStartMillis(0)
{
  _alto.connectPageSink(&_printTray);
}

AltoHardware* InterimSession::machine() {
  return _alto.machine();
}

void InterimSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _alto.loadPack(unit, _activity.counting(unit, pack));
}

void InterimSession::loadTridentPack(int drive, DiskPack* pack) {
  _alto.loadTridentPack(drive, _activity.countingTrident(drive, pack));
}

void InterimSession::connectAudioSink(AudioSink* sink) {
  _alto.connectAudioSink(_activity.counting(sink));
  _loudspeaker.connect(sink);
}

void InterimSession::plugLoudspeaker() {
  _alto.plugIntoUtilityPort(&_loudspeaker);
}

void InterimSession::plugIntoCable(EthernetCable* cable) {
  _cable = cable;
  _alto.connectHostInterface(cable);
}

const PrintTray& InterimSession::printTray() const {
  return _printTray;
}

const AltoScreen* InterimSession::screen() const {
  return &_screen;
}

PacedInput* InterimSession::input() {
  return _alto.input();
}

HostPointer* InterimSession::pointer() {
  return &_pointer;
}

void InterimSession::step() {
  startFrame(_host->nowMillis());
  _alto.run(_pacer.cyclesFor(_frameStartMillis));
  endFrame();
}

void InterimSession::startFrame(double startMillis) {
  _haltedAtFrameStart = _alto.isHalted();
  _frameStartMillis   = startMillis;
  _mouseFollower.step();
  _cable->receivePending();
}

void InterimSession::plugInto(EthernetTransceiver* transceiver) {
  _alto.plugInto(transceiver);
}

void InterimSession::cycle() {
  _alto.cycle();
}

void InterimSession::endFrame() {
  _host->showFrame();
  measureSpeed(_frameStartMillis);
  _host->showActivity(_activity, _alto.isHalted());
  _activity.startFrame();
  showHaltOnce(_haltedAtFrameStart);
}

void InterimSession::measureSpeed(double startMillis) {
  if (_speedMeter.frameRan(_alto.cycles(), startMillis, _host->nowMillis())) {
    _host->showSpeed(_speedMeter.speed());
  }
}

void InterimSession::showHaltOnce(bool wasHalted) {
  if (!wasHalted && _alto.isHalted()) {
    _host->showHalt(_alto.haltReason(), _alto.cycles());
  }
}

long long InterimSession::cycles() const {
  return _alto.cycles();
}

bool InterimSession::isHalted() const {
  return _alto.isHalted();
}

const std::string& InterimSession::haltReason() const {
  return _alto.haltReason();
}

void InterimSession::saveTo(SnapshotWriter* writer) const {
  _alto.saveTo(writer);
}

void InterimSession::restoreFrom(SnapshotReader* reader) {
  _alto.restoreFrom(reader);
  _alto.input()->pacer()->releaseAll();
  _activity.startFrame();
}
