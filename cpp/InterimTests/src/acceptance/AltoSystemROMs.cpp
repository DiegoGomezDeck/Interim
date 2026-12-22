#include "AltoSystemROMs.hpp"

#include "acceptance/AltoPROMs.hpp"


AltoSystemROMs::AltoSystemROMs(const AltoSystem* system) :
  _proms(AltoPROMs::of(*system)),
  _microcode(&_proms, &system->microcodePROMs()),
  _constants(&_proms, &system->constantPROMs()),
  _dispatch(&_proms, &system->dispatchPROMChip())
{
}

const MicroInstructionROM* AltoSystemROMs::microcode() const {
  return &_microcode;
}

const ConstantROM* AltoSystemROMs::constants() const {
  return &_constants;
}

const DispatchPROM* AltoSystemROMs::dispatch() const {
  return &_dispatch;
}
