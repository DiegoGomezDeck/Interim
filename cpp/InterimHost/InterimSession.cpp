#include "InterimSession.hpp"


static const double ONE_SECOND_MILLIS = 1000;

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
  _host(host)
{
}

AltoII* InterimSession::machine() {
  return _alto.machine();
}

void InterimSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _activity.loadPack(unit, pack);
}

void InterimSession::connectAudioSink(AudioSink* sink) {
  _activity.connectAudioSink(_alto.dac(), sink);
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
  const bool   wasHalted   = _alto.isHalted();
  const double startMillis = _host->nowMillis();
  runFrame(startMillis);
  _host->showFrame();
  measureSpeed(startMillis);
  _host->showActivity(_activity, _alto.isHalted());
  _activity.startFrame();
  showHaltOnce(wasHalted);
}

void InterimSession::runFrame(double startMillis) {
  const int cycles = _pacer.cyclesFor(startMillis);
  _mouseFollower.step();
  _alto.run(cycles);
  _input.elapse(cycles);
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
