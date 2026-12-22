#ifndef InterimMachine_Emscripten_hpp
#define InterimMachine_Emscripten_hpp

#include "MachineDisplay.hpp"
#include "MachineDisplays.hpp"
#include "Run.hpp"
#include "activity/AltoHardwareActivity.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskUnit.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "files/TridentPackFiles.hpp"
#include "input/HostPointer.hpp"
#include "input/PacedInput.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/SteppedMachine.hpp"
#include "session/InterimSession.hpp"
#include "session/InterimSessionHost.hpp"
#include "session/PrintTray.hpp"
#include "session/Speed.hpp"
#include "system/AltoHardware.hpp"

#include <memory>
#include <string>
#include <vector>


class InterimMachine_Emscripten : public InterimSessionHost, public FocusableMachine, public SteppedMachine {
private:
  const int                             _index;
  const PROMImageFiles                  _proms;
  InterimSession                        _session;
  const std::unique_ptr<MachineDisplay> _display;
  const std::unique_ptr<DiskPackFile>   _pack0;
  const std::unique_ptr<DiskPackFile>   _pack1;
  const TridentPackFiles                _tridentPacks;

  static std::unique_ptr<DiskPackFile> packAt(const std::string& path);

  void load(DiskUnit unit, DiskPackFile* pack);

  void loadTridentPacks();

public:
  InterimMachine_Emscripten(int index, const MachineDisplays* displays, const std::string& promFolder, const Run& run);

  InterimMachine_Emscripten(const InterimMachine_Emscripten&) = delete;

  InterimMachine_Emscripten& operator=(const InterimMachine_Emscripten&) = delete;

  void step() override;

  bool isHalted() const override;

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
