#ifndef AltoHardwareActivity_hpp
#define AltoHardwareActivity_hpp

#include "activity/AudioActivity.hpp"
#include "activity/CountingAudioSink.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/CountingTaskSpecificFunctions.hpp"
#include "activity/DiabloLights.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"
#include "activity/TridentLights.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"
#include "trident/TridentController.hpp"

#include <string>
#include <vector>


class AltoHardwareActivity {
public:
  static const int TRIDENT_DRIVES = TridentController::DRIVES;

private:
  static const int DRIVES  = 2;
  static const int NOVA_PC = 6;

  AltoHardware* const                         _alto;
  TaskActivity                                _tasks;
  DiskActivity*                               _disks[DRIVES];
  DiskActivity*                               _tridents[TRIDENT_DRIVES];
  AudioActivity                               _audio;
  AudioActivity                               _loudspeaker;
  std::vector<CountingTaskSpecificFunctions*> _countingFunctions;
  std::vector<CountingDiskPack*>              _countingPacks;
  DiabloLights*                               _lights[DRIVES];
  TridentLights*                              _tridentLights[TRIDENT_DRIVES];
  std::vector<CountingAudioSink*>             _countingSinks;
  long long                                   _frameStartCycles;
  int                                         _frameStartNovaPC;

  void countEveryTaskButTheEmulator();

  void count(Task task);

  DiskPack* counting(DiskPack* pack, DiskActivity* activity);

  AudioSink* counting(AudioSink* sink, AudioActivity* activity);

  bool hasBoardFor(Task task) const;

public:
  explicit AltoHardwareActivity(AltoHardware* alto);

  ~AltoHardwareActivity();

  AltoHardwareActivity(const AltoHardwareActivity&) = delete;

  AltoHardwareActivity& operator=(const AltoHardwareActivity&) = delete;

  DiskPack* counting(DiskUnit unit, DiskPack* pack);

  DiskPack* countingTrident(int drive, DiskPack* pack);

  AudioSink* counting(AudioSink* sink);

  AudioSink* countingLoudspeaker(AudioSink* sink);

  int frameCycles() const;

  int taskCycles(Task task) const;

  int groupCycles(const std::string& group) const;

  int groupPercent(const std::string& group) const;

  bool isShown(Task task) const;

  int emulatorMPC() const;

  int novaPC() const;

  bool isNovaPCMoving() const;

  const DiabloLights& lights(DiskUnit unit) const;

  const TridentLights& tridentLights(int drive) const;

  int dacSamples() const;

  int dacSwing() const;

  bool isLoudspeakerSounding() const;

  void startFrame();

};


#endif
