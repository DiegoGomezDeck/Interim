#include "InterimSession.hpp"


static const double ONE_SECOND_MILLIS = 1000;

InterimSession::InterimSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, InterimSessionHost* host) :
  _microcode(proms, &system->microcodePROMs()),
  _constants(proms, &system->constantPROMs()),
  _dispatchChip(),
  _dispatch(proms, &_dispatchChip),
  _devices(),
  _dac(&_devices),
  _mainMemory(system->newMainMemory(&_dac)),
  _mouseLocation(_mainMemory.get()),
  _alto(&_microcode, &_constants, _mainMemory.get(), &system->systemType(), controlMemory, &_dispatch, AltoII::DEFAULT_HOST_ADDRESS),
  _screen(&_alto.frameBuffer()),
  _activity(&_alto),
  _pacer(),
  _input(&_devices),
  _mouseFollower(&_mouseLocation, &_input),
  _pointer(&_mouseLocation, &_mouseFollower, _screen.width(), _screen.height()),
  _speedMeter(ONE_SECOND_MILLIS),
  _host(host)
{
  _alto.connectMouse(_devices.mouse());
}

void InterimSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _activity.loadPack(unit, pack);
}

void InterimSession::connectAudioSink(AudioSink* sink) {
  _activity.connectAudioSink(&_dac, sink);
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
  if (_speedMeter.frameRan(_alto.clock()->cycles(), startMillis, _host->nowMillis())) {
    _host->showSpeed(_speedMeter.speed());
  }
}

void InterimSession::showHaltOnce(bool wasHalted) {
  if (!wasHalted && _alto.isHalted()) {
    _host->showHalt(_alto.haltReason(), _alto.clock()->cycles());
  }
}

long long InterimSession::cycles() const {
  return _alto.clock()->cycles();
}

bool InterimSession::isHalted() const {
  return _alto.isHalted();
}

const std::string& InterimSession::haltReason() const {
  return _alto.haltReason();
}
