#ifndef AltoIIDiagnosticRun_hpp
#define AltoIIDiagnosticRun_hpp

#include "acceptance/KeySchedule.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/OneKRAMConfiguration.hpp"
#include "disk/DiskPack.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/ROMFolderPROMs.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "input/MouseHand.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/Alto.hpp"
#include "system/AltoBoards.hpp"

#include <memory>
#include <string>
#include <vector>


class AltoIIDiagnosticRun {
private:
  static const int KEY_DOWN_CYCLES = 200000;
  static const int KEY_UP_CYCLES   = 200000;

  DiskPackFile                              _pack;
  const ROMFolderPROMs                      _proms;
  const OneKRAMConfiguration                _oneKRAM;
  Alto                                      _alto;
  MouseHand                                 _mouseHand;
  SteadyClock                               _clock;
  CycleProgress                             _progress;
  std::vector<std::unique_ptr<KeySchedule>> _schedules;
  long long                                 _cycle;

  void playSchedules();

public:
  AltoIIDiagnosticRun(const std::string& diskPath, long long cycles, const AltoBoards& boards);

  void loadTridentPack(int drive, DiskPack* pack);

  void typeAt(long long cycle, const std::vector<AltoKey>& keys);

  void runUntil(long long cycle);

  void moveMouse(int dx, int dy);

  InputDevices& devices();

  const FrameBuffer& frameBuffer() const;

  const ControlRAM& controlRAM();

  std::string writeScreen(const std::string& file) const;

};


#endif
