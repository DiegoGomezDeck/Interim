#ifndef AltoHardwareActivity_hpp
#define AltoHardwareActivity_hpp

#include "activity/AudioActivity.hpp"
#include "activity/CountingAudioSink.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/CountingTaskSpecificFunctions.hpp"
#include "activity/CountingTridentPack.hpp"
#include "activity/DiabloLights.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"
#include "activity/TridentLights.hpp"
#include "audio/AudioDAC.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"
#include "trident/TridentController.hpp"
#include "trident/TridentPack.hpp"

#include <vector>


class AltoHardwareActivity {
private:
  static const int DRIVES         = 2;
  static const int TRIDENT_DRIVES = TridentController::DRIVES;
  static const int NOVA_PC        = 6;

  AltoHardware* const                         _alto;
  TaskActivity                                _tasks;
  DiskActivity                                _disks[DRIVES];
  DiskActivity                                _tridents[TRIDENT_DRIVES];
  AudioActivity                               _audio;
  std::vector<CountingTaskSpecificFunctions*> _countingFunctions;
  CountingDiskPack*                           _countingPacks[DRIVES];
  CountingTridentPack*                        _countingTridentPacks[TRIDENT_DRIVES];
  CountingAudioSink*                          _countingSink;
  long long                                   _frameStartCycles;
  int                                         _frameStartNovaPC;
  bool                                        _isTridentConnected;

  void countEveryTaskButTheEmulator();

  void count(Task task);

  bool hasBoardFor(Task task) const;

public:
  explicit AltoHardwareActivity(AltoHardware* alto);

  ~AltoHardwareActivity();

  AltoHardwareActivity(const AltoHardwareActivity&) = delete;

  AltoHardwareActivity& operator=(const AltoHardwareActivity&) = delete;

  void loadPack(DiskUnit unit, DiskPack* pack);

  void connectTrident();

  void loadTridentPack(int drive, TridentPack* pack);

  void connectAudioSink(AudioDAC* dac, AudioSink* sink);

  int frameCycles() const;

  int taskCycles(Task task) const;

  bool isShown(Task task) const;

  int emulatorMPC() const;

  int novaPC() const;

  bool isNovaPCMoving() const;

  DiabloLights lights(DiskUnit unit) const;

  TridentLights tridentLights(int drive) const;

  int dacSamples() const;

  void startFrame();

};


#endif
