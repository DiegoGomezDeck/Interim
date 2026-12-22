#include "AltoSystemRig.hpp"

#include "acceptance/AltoIIPROMs.hpp"


AltoSystemRig::AltoSystemRig(const AltoSystem* system) :
  _oneKRAM(),
  _proms(AltoIIPROMs::dispatchFolder(), system->promFolder()),
  _microcode(&_proms, &system->microcodePROMs()),
  _constants(&_proms, &system->constantPROMs()),
  _dispatch(&_proms, &system->dispatchPROMChip()),
  _devices(system->newInputDevices()),
  _dac(_devices.get()),
  _mainMemory(system->newMainMemory(&_dac)),
  _machine(&_microcode, &_constants, _mainMemory.get(), &system->systemType(), &_oneKRAM, &_dispatch, AltoHardware::DEFAULT_HOST_ADDRESS)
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
