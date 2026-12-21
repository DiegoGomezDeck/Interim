#ifndef Interim_Emscripten_hpp
#define Interim_Emscripten_hpp

#include "AudioOutput_Emscripten.hpp"
#include "Display_Emscripten.hpp"
#include "InputDevices_Emscripten.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "cpu/ControlMemoryConfiguration.hpp"
#include "cpu/PROMImages.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/Speed.hpp"
#include "system/AltoHardware.hpp"
#include "system/AltoSystem.hpp"
#include "trident/TridentPack.hpp"

#include <string>


class Interim_Emscripten : public InterimSessionHost {
private:
  InterimSession          _session;
  Display_Emscripten      _display;
  InputDevices_Emscripten _input;
  AudioOutput_Emscripten  _audioOutput;

public:
  Interim_Emscripten(const std::string& canvasID, const PROMImages* proms, const AltoSystem* system, const ControlMemoryConfiguration* controlMemory, int hostAddress);

  Interim_Emscripten(const Interim_Emscripten&) = delete;

  Interim_Emscripten& operator=(const Interim_Emscripten&) = delete;

  ~Interim_Emscripten();

  void loadPack(DiskUnit unit, DiskPack* pack);

  void connectTrident();

  void loadTridentPack(int drive, TridentPack* pack);

  void start();

  void step();

  AltoHardware* machine();

  long long cycles() const;

  void paste(const std::string& text);

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

};


#endif
