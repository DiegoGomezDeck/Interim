#ifndef Interim_Emscripten_hpp
#define Interim_Emscripten_hpp

#include "AltoHardwareActivity.hpp"
#include "AudioOutput_Emscripten.hpp"
#include "Display_Emscripten.hpp"
#include "FrameBufferScreen.hpp"
#include "InputDevices_Emscripten.hpp"
#include "InterimSessionHost.hpp"
#include "PacedInput.hpp"
#include "RealTimePacer.hpp"
#include "Speed.hpp"
#include "SpeedMeter.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "system/Alto.hpp"
#include "system/AltoSystem.hpp"

#include <string>


class Interim_Emscripten : public InterimSessionHost {
private:
  Alto                    _alto;
  FrameBufferScreen       _screen;
  AltoHardwareActivity    _activity;
  RealTimePacer           _pacer;
  Display_Emscripten      _display;
  PacedInput              _pacedInput;
  InputDevices_Emscripten _input;
  SpeedMeter              _speedMeter;
  AudioOutput_Emscripten  _audioOutput;

  void measureSpeed(double startMillis);

public:
  Interim_Emscripten(const std::string& canvasID, const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress);

  Interim_Emscripten(const Interim_Emscripten&) = delete;

  Interim_Emscripten& operator=(const Interim_Emscripten&) = delete;

  ~Interim_Emscripten();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void start();

  void step();

  long long cycles() const;

  void paste(const std::string& text);

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

};


#endif
