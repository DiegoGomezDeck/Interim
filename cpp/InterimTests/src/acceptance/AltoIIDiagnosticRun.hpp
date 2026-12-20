#ifndef AltoIIDiagnosticRun_hpp
#define AltoIIDiagnosticRun_hpp

#include "acceptance/KeySchedule.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/DispatchPROM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseHand.hpp"
#include "memory/XMMainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoHardware.hpp"
#include "trident/TridentPack.hpp"

#include <memory>
#include <string>
#include <vector>


class AltoIIDiagnosticRun {
private:
  static const int KEY_DOWN_CYCLES = 200000;
  static const int KEY_UP_CYCLES   = 200000;

  const PROMImageFiles                      _proms;
  const MicroInstructionROM                 _rom;
  const ConstantROM                         _constants;
  const PROMImageFiles                      _dispatchPROMs;
  const DispatchPROM                        _dispatch;
  DiskPackFile                              _pack;
  InputDevices                              _devices;
  XMMainMemory                              _mainMemory;
  AltoHardware                              _alto;
  MouseHand                                 _mouseHand;
  SteadyClock                               _clock;
  CycleProgress                             _progress;
  std::vector<std::unique_ptr<KeySchedule>> _schedules;
  long long                                 _cycle;
  bool                                      _tridentConnected;

  void playSchedules();

public:
  AltoIIDiagnosticRun(const std::string& diskPath, long long cycles);

  void loadTridentPack(int drive, TridentPack* pack);

  void typeAt(long long cycle, const std::vector<AltoKey>& keys);

  void runUntil(long long cycle);

  void moveMouse(int dx, int dy);

  InputDevices& devices();

  const FrameBuffer& frameBuffer() const;

  const ControlRAM& controlRAM() const;

  std::string writeScreen(const std::string& file) const;

};


#endif
