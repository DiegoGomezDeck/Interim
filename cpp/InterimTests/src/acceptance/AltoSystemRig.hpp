#ifndef AltoSystemRig_hpp
#define AltoSystemRig_hpp

#include "acceptance/AltoSystemROMs.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "input/InputDevices.hpp"
#include "memory/MainMemory.hpp"
#include "system/AltoBoards.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoSystem.hpp"

#include <memory>


class AltoSystemRig {
private:
  const OneKRAMConfiguration          _oneKRAM;
  const AltoSystemROMs                _roms;
  const std::unique_ptr<InputDevices> _devices;
  AudioDAC                            _dac;
  const std::unique_ptr<MainMemory>   _mainMemory;
  AltoHardware                        _machine;

public:
  AltoSystemRig(const AltoSystem* system, const AltoBoards& boards);

  AltoSystemRig(const AltoSystemRig&) = delete;

  AltoSystemRig& operator=(const AltoSystemRig&) = delete;

  AltoHardware* machine();

  const AltoHardware* machine() const;

  InputDevices* devices();

  AudioDAC* dac();

  MainMemory* mainMemory();

};


#endif
