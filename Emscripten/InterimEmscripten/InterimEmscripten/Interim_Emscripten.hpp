#ifndef Interim_Emscripten_hpp
#define Interim_Emscripten_hpp

#include "AudioOutput_Emscripten.hpp"
#include "Display_Emscripten.hpp"
#include "InputDevices_Emscripten.hpp"
#include "Run.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/TridentPackFiles.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/Speed.hpp"
#include "system/AltoHardware.hpp"

#include <memory>
#include <string>


class Interim_Emscripten : public InterimSessionHost {
private:
  const PROMImageFiles                _proms;
  InterimSession                      _session;
  Display_Emscripten                  _display;
  InputDevices_Emscripten             _input;
  AudioOutput_Emscripten              _audioOutput;
  const std::unique_ptr<DiskPackFile> _pack0;
  const std::unique_ptr<DiskPackFile> _pack1;
  const TridentPackFiles              _tridentPacks;

  static std::unique_ptr<DiskPackFile> packAt(const std::string& path);

  void load(DiskUnit unit, DiskPackFile* pack);

  void connectTrident();

public:
  Interim_Emscripten(const std::string& canvasID, const std::string& promFolder, const Run& run);

  Interim_Emscripten(const Interim_Emscripten&) = delete;

  Interim_Emscripten& operator=(const Interim_Emscripten&) = delete;

  ~Interim_Emscripten();

  void start();

  void step();

  AltoHardware* machine();

  long long cycles() const;

  const DiskPackFile* pack(DiskUnit unit) const;

  void paste(const std::string& text);

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

};


#endif
