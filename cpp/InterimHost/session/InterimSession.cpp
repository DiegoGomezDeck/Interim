#include "InterimSession.hpp"


static const double ONE_SECOND_MILLIS = 1000;
static const int    ONE_CYCLE         = 1;

InterimSession::InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress, InterimSessionHost* host) :
  _alto(proms, system, controlMemory, hostAddress),
  _mouseLocation(_alto.mainMemory()),
  _screen(&_alto.frameBuffer()),
  _activity(_alto.machine()),
  _pacer(),
  _input(_alto.devices()),
  _mouseFollower(&_mouseLocation, &_input),
  _pointer(&_mouseLocation, &_mouseFollower, _screen.width(), _screen.height()),
  _speedMeter(ONE_SECOND_MILLIS),
  _noCable(),
  _cable(&_noCable),
  _printTray(host),
  _host(host),
  _haltedAtFrameStart(false),
  _frameStartMillis(0)
{
}

AltoHardware* InterimSession::machine() {
  return _alto.machine();
}

void InterimSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _activity.loadPack(unit, pack);
}

void InterimSession::connectTrident() {
  _activity.connectTrident();
}

void InterimSession::loadTridentPack(int drive, DiskPack* pack) {
  _activity.loadTridentPack(drive, pack);
}

void InterimSession::connectAudioSink(AudioSink* sink) {
  _activity.connectAudioSink(_alto.dac(), sink);
}

void InterimSession::plugIntoCable(EthernetCable* cable) {
  _cable = cable;
  _alto.machine()->connectHostInterface(cable);
}

void InterimSession::connectDover() {
  _alto.machine()->connectOrbit();
  _alto.machine()->connectPageSink(&_printTray);
}

const PrintTray& InterimSession::printTray() const {
  return _printTray;
}

const AltoScreen* InterimSession::screen() const {
  return &_screen;
}

PacedInput* InterimSession::input() {
  return &_input;
}

HostPointer* InterimSession::pointer() {
  return &_pointer;
}

void InterimSession::step() {
  startFrame(_host->nowMillis());
  _input.run(_alto.machine(), _pacer.cyclesFor(_frameStartMillis));
  endFrame();
}

void InterimSession::startFrame(double startMillis) {
  _haltedAtFrameStart = _alto.isHalted();
  _frameStartMillis   = startMillis;
  _mouseFollower.step();
  _cable->receivePending();
}

void InterimSession::plugInto(EthernetTransceiver* transceiver) {
  _alto.machine()->connectTransceiver(transceiver);
}

void InterimSession::cycle() {
  _input.run(_alto.machine(), ONE_CYCLE);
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
