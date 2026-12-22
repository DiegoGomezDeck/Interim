#ifndef AltoSystemRig_hpp
#define AltoSystemRig_hpp

#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/InputDevices.hpp"
#include "memory/MainMemory.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoSystem.hpp"

#include <memory>


class AltoSystemRig {
private:
  const OneKRAMConfiguration          _oneKRAM;
  const ROMFolderPROMs                _proms;
  const MicroInstructionROM           _microcode;
  const ConstantROM                   _constants;
  const DispatchPROM                  _dispatch;
  const std::unique_ptr<InputDevices> _devices;
  AudioDAC                            _dac;
  const std::unique_ptr<MainMemory>   _mainMemory;
  AltoHardware                        _machine;

public:
  explicit AltoSystemRig(const AltoSystem* system);

  AltoSystemRig(const AltoSystemRig&) = delete;

  AltoSystemRig& operator=(const AltoSystemRig&) = delete;

  AltoHardware* machine();

  const AltoHardware* machine() const;

  InputDevices* devices();

  AudioDAC* dac();

  MainMemory* mainMemory();

};


#endif
