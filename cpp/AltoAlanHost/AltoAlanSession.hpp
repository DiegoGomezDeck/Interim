#ifndef AltoAlanSession_hpp
#define AltoAlanSession_hpp

#include "AltoAlanSessionHost.hpp"
#include "AltoIIActivity.hpp"
#include "AltoIIRunner.hpp"
#include "AltoScreen.hpp"
#include "AltoSystem.hpp"
#include "FrameBufferScreen.hpp"
#include "HostPointer.hpp"
#include "MouseFollower.hpp"
#include "MouseLocation.hpp"
#include "PacedInput.hpp"
#include "RealTimePacer.hpp"
#include "SpeedMeter.hpp"
#include "audio/AudioDAC.hpp"
#include "audio/AudioSink.hpp"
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

#include <memory>
#include <string>


class AltoAlanSession {
private:
  const MicroInstructionROM         _microcode;
  const ConstantROM                 _constants;
  const NewDispatchPROMChip         _dispatchChip;
  const DispatchPROM                _dispatch;
  InputDevices                      _devices;
  AudioDAC                          _dac;
  const std::unique_ptr<MainMemory> _mainMemory;
  const MouseLocation               _mouseLocation;
  AltoII                            _alto;
  FrameBufferScreen                 _screen;
  AltoIIRunner                      _runner;
  AltoIIActivity                    _activity;
  RealTimePacer                     _pacer;
  PacedInput                        _input;
  MouseFollower                     _mouseFollower;
  HostPointer                       _pointer;
  SpeedMeter                        _speedMeter;
  AltoAlanSessionHost* const        _host;

  void runFrame(double startMillis);

  void measureSpeed(double startMillis);

  void showHaltOnce(bool wasHalted);

public:
  AltoAlanSession(const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, AltoAlanSessionHost* host);

  AltoAlanSession(const AltoAlanSession&) = delete;

  AltoAlanSession& operator=(const AltoAlanSession&) = delete;

  void loadPack(DiskUnit unit, DiskPack* pack);

  void connectAudioSink(AudioSink* sink);

  const AltoScreen* screen() const;

  PacedInput* input();

  HostPointer* pointer();

  void step();

  long long cycles() const;

  bool isHalted() const;

  const std::string& haltReason() const;

};


#endif
