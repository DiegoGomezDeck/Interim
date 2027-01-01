#ifndef InterimMachine_Emscripten_hpp
#define InterimMachine_Emscripten_hpp

#include "PostedDisplay_Emscripten.hpp"
#include "Run.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioSampleBatch.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "hardwaresound/HardwareNoiseBatch.hpp"
#include "panels/SpeedBars.hpp"
#include "running/RunSession.hpp"
#include "room/HeldLights.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/MillisClock.hpp"
#include "session/PrintTray.hpp"
#include "session/Speed.hpp"
#include "snapshots/MachineSnapshot.hpp"

#include <string>
#include <vector>


class InterimMachine_Emscripten : public InterimSessionHost {
private:
  const int                _index;
  const Run                _run;
  MillisClock* const       _clock;
  const ROMFolderPROMs     _proms;
  RunSession               _runSession;
  PostedDisplay_Emscripten _display;
  SpeedBars                _speedBars;
  HeldLights               _lights;
  AudioSampleBatch         _sound;
  HardwareNoiseBatch       _noises;

  void showLights() const;

  void showTyping() const;

  void showPrintedPage(const PrintTray& tray, int index) const;

public:
  InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, MillisClock* clock);

  InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, const MachineSnapshot& snapshot, MillisClock* clock);

  InterimMachine_Emscripten(const InterimMachine_Emscripten&) = delete;

  InterimMachine_Emscripten& operator=(const InterimMachine_Emscripten&) = delete;

  RunSession* runSession();

  void changePack(DiskUnit unit, const std::string& path);

  void powerOff();

  void powerOn();

  void showPower() const;

  void showPrintedPages() const;

  void sendSound();

  void sendNoises();

  long long cycles() const;

  const DiskPackFile* pack(DiskUnit unit) const;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

  void pagePrinted(const PrintTray& tray) override;

  std::vector<unsigned char> printedPagesPDF() const;

};


#endif
