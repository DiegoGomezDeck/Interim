#ifndef Alto_hpp
#define Alto_hpp

#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/NewDispatchPROMChip.hpp"
#include "cpu/PROMImages.hpp"
#include "display/FrameBuffer.hpp"
#include "input/InputDevices.hpp"
#include "memory/MainMemory.hpp"
#include "system/AltoII.hpp"
#include "system/AltoSystem.hpp"

#include <string>


class Alto {
private:
  const MicroInstructionROM _microcode;
  const ConstantROM         _constants;
  const NewDispatchPROMChip _dispatchChip;
  const DispatchPROM        _dispatch;
  InputDevices* const       _devices;
  AudioDAC                  _dac;
  MainMemory* const         _mainMemory;
  AltoII                    _machine;

public:
  Alto(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress);

  ~Alto();

  AltoII* machine();

  InputDevices* devices();

  AudioDAC* dac();

  const MainMemory* mainMemory() const;

  const FrameBuffer& frameBuffer() const;

  void run(int cycles);

  long long cycles() const;

  bool isHalted() const;

  const std::string& haltReason() const;

};


#endif
