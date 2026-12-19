#ifndef Interim_Emscripten_hpp
#define Interim_Emscripten_hpp

#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "AudioOutput_Emscripten.hpp"
#include "Display_Emscripten.hpp"
#include "FrameBufferScreen.hpp"
#include "InputDevices_Emscripten.hpp"
#include "RealTimePacer.hpp"
#include "SpeedMeter.hpp"
#include "audio/AudioDAC.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "cpu/NewDispatchPROMChip.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "input/InputDevices.hpp"
#include "memory/MainMemory.hpp"
#include "system/AltoII.hpp"
#include "system/AltoSystem.hpp"

#include <memory>
#include <string>


class Interim_Emscripten {
private:
  const MicroInstructionROM         _microcode;
  const ConstantROM                 _constants;
  const NewDispatchPROMChip         _dispatchChip;
  const DispatchPROM                _dispatch;
  InputDevices                      _devices;
  AudioDAC                          _dac;
  const std::unique_ptr<MainMemory> _mainMemory;
  AltoII                            _alto;
  FrameBufferScreen                 _screen;
  AltoIIRunner                      _runner;
  AltoIIActivity                    _activity;
  RealTimePacer                     _pacer;
  Display_Emscripten                _display;
  InputDevices_Emscripten           _input;
  SpeedMeter                        _speedMeter;
  AudioOutput_Emscripten            _audioOutput;

  void reportHalt() const;

  void measureSpeed(double startMillis);

  void reportSpeed() const;

  void reportActivity() const;

public:
  Interim_Emscripten(const std::string& canvasID, const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory);

  Interim_Emscripten(const Interim_Emscripten&) = delete;

  Interim_Emscripten& operator=(const Interim_Emscripten&) = delete;

  ~Interim_Emscripten();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void start();

  void step();

  long long cycles() const;

  void paste(const std::string& text);

};


#endif
