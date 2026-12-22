#include "AltoSystemRig.hpp"


AltoSystemRig::AltoSystemRig(const AltoSystem* system, const AltoBoards& boards) :
  _oneKRAM(),
  _roms(system),
  _devices(system->newInputDevices()),
  _dac(_devices.get()),
  _mainMemory(system->newMainMemory(&_dac)),
  _machine(_roms.microcode(), _roms.constants(), _mainMemory.get(), &system->systemType(), &_oneKRAM, _roms.dispatch(), AltoHardware::DEFAULT_HOST_ADDRESS, boards)
{
  _machine.connectMouse(_devices->mouse());
}

AltoHardware* AltoSystemRig::machine() {
  return &_machine;
}

const AltoHardware* AltoSystemRig::machine() const {
  return &_machine;
}

InputDevices* AltoSystemRig::devices() {
  return _devices.get();
}

AudioDAC* AltoSystemRig::dac() {
  return &_dac;
}

MainMemory* AltoSystemRig::mainMemory() {
  return _mainMemory.get();
}
