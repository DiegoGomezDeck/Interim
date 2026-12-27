#ifndef InterimMachine_Emscripten_hpp
#define InterimMachine_Emscripten_hpp

#include "PostedDisplay_Emscripten.hpp"
#include "Run.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/HostPointer.hpp"
#include "input/PacedInput.hpp"
#include "panels/SpeedBars.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "running/RunSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/MillisClock.hpp"
#include "session/PrintTray.hpp"
#include "session/Speed.hpp"
#include "snapshots/MachineSnapshot.hpp"
#include "system/AltoHardware.hpp"

#include <string>
#include <vector>


class InterimMachine_Emscripten : public InterimSessionHost, public FocusableMachine, public SteppedMachine {
private:
  const int                _index;
  const Run                _run;
  MillisClock* const       _clock;
  const PROMImageFiles     _proms;
  RunSession               _runSession;
  PostedDisplay_Emscripten _display;
  SpeedBars                _speedBars;

  void showPrintedPage(const PrintTray& tray, int index) const;

public:
  InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, MillisClock* clock);

  InterimMachine_Emscripten(int index, const std::string& promFolder, const Run& run, const MachineSnapshot& snapshot, MillisClock* clock);

  InterimMachine_Emscripten(const InterimMachine_Emscripten&) = delete;

  InterimMachine_Emscripten& operator=(const InterimMachine_Emscripten&) = delete;

  void powerOff();

  void powerOn();

  void showPower() const;

  void showPrintedPages() const;

  void step() override;

  bool isHalted() const override;

  bool isOff() const;

  MachineSnapshot snapshot() const;

  CycledMachine* cycledMachine();

  AltoHardware* machine();

  long long cycles() const;

  const DiskPackFile* pack(DiskUnit unit) const;

  PacedInput* input() override;

  HostPointer* pointer() override;

  void connectAudioSink(AudioSink* sink) override;

  double nowMillis() override;

  void showFrame() override;

  void showSpeed(const Speed& speed) override;

  void showActivity(const AltoHardwareActivity& activity, bool halted) override;

  void showHalt(const std::string& reason, long long cycles) override;

  void pagePrinted(const PrintTray& tray) override;

  std::vector<unsigned char> printedPagesPDF() const;

};


#endif
