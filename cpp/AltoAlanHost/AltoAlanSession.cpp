#include "AltoAlanSession.hpp"


static const double ONE_SECOND_MILLIS = 1000;

AltoAlanSession::AltoAlanSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, AltoAlanSessionHost* host) :
  _microcode(proms, &system->microcodePROMs()),
  _constants(proms, &system->constantPROMs()),
  _dispatchChip(),
  _dispatch(proms, &_dispatchChip),
  _devices(),
  _dac(&_devices),
  _mainMemory(system->newMainMemory(&_dac)),
  _mouseLocation(_mainMemory.get()),
  _alto(&_microcode, &_constants, _mainMemory.get(), AltoII::DEFAULT_HOST_ADDRESS),
  _screen(&_alto.frameBuffer()),
  _runner(&_alto),
  _activity(&_alto, &_runner),
  _pacer(),
  _input(&_devices),
  _mouseFollower(&_mouseLocation, &_input),
  _pointer(&_mouseLocation, &_mouseFollower, _screen.width(), _screen.height()),
  _speedMeter(ONE_SECOND_MILLIS),
  _host(host)
{
  _alto.configureSystemType(&system->systemType());
  _alto.configureDispatchPROM(&_dispatch);
  _alto.configureControlMemory(controlMemory);
  _alto.connectMouse(_devices.mouse());
}

void AltoAlanSession::loadPack(DiskUnit unit, DiskPack* pack) {
  _activity.loadPack(unit, pack);
}

void AltoAlanSession::connectAudioSink(AudioSink* sink) {
  _activity.connectAudioSink(&_dac, sink);
}

const AltoScreen* AltoAlanSession::screen() const {
  return &_screen;
}

PacedInput* AltoAlanSession::input() {
  return &_input;
}

HostPointer* AltoAlanSession::pointer() {
  return &_pointer;
}

void AltoAlanSession::step() {
  const bool   wasHalted   = _runner.isHalted();
  const double startMillis = _host->nowMillis();
  runFrame(startMillis);
  _host->showFrame();
  measureSpeed(startMillis);
  _host->showActivity(_activity, _runner.isHalted());
  _activity.startFrame();
  showHaltOnce(wasHalted);
}

void AltoAlanSession::runFrame(double startMillis) {
  const int cycles = _pacer.cyclesFor(startMillis);
  _mouseFollower.step();
  _runner.run(cycles);
  _input.elapse(cycles);
}

void AltoAlanSession::measureSpeed(double startMillis) {
  if (_speedMeter.frameRan(_runner.cycles(), startMillis, _host->nowMillis())) {
    _host->showSpeed(_speedMeter.speed());
  }
}

void AltoAlanSession::showHaltOnce(bool wasHalted) {
  if (!wasHalted && _runner.isHalted()) {
    _host->showHalt(_runner.haltReason(), _runner.cycles());
  }
}

long long AltoAlanSession::cycles() const {
  return _runner.cycles();
}

bool AltoAlanSession::isHalted() const {
  return _runner.isHalted();
}

const std::string& AltoAlanSession::haltReason() const {
  return _runner.haltReason();
}
