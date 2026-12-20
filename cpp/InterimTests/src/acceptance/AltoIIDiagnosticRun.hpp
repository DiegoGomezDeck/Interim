#ifndef AltoIIDiagnosticRun_hpp
#define AltoIIDiagnosticRun_hpp

#include "acceptance/KeySchedule.hpp"
#include "acceptance/NewDispatchPROMFile.hpp"
#include "cpu/ConstantROM.hpp"
#include "cpu/ControlRAM.hpp"
#include "cpu/MicroInstructionROM.hpp"
#include "display/FrameBuffer.hpp"
#include "files/DiskPackFile.hpp"
#include "files/PROMImageFiles.hpp"
#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"
#include "memory/XMMainMemory.hpp"
#include "progress/CycleProgress.hpp"
#include "progress/SteadyClock.hpp"
#include "system/AltoHardware.hpp"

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
  const NewDispatchPROMFile                 _dispatch;
  DiskPackFile                              _pack;
  InputDevices                              _devices;
  XMMainMemory                              _mainMemory;
  AltoHardware                              _alto;
  SteadyClock                               _clock;
  CycleProgress                             _progress;
  std::vector<std::unique_ptr<KeySchedule>> _schedules;
  int                                       _cycle;

  void playSchedules();

public:
  AltoIIDiagnosticRun(const std::string& diskPath, int cycles);

  void typeAt(int cycle, const std::vector<AltoKey>& keys);

  void runUntil(int cycle);

  InputDevices& devices();

  const FrameBuffer& frameBuffer() const;

  const ControlRAM& controlRAM() const;

  std::string writeScreen(const std::string& file) const;

};


#endif
