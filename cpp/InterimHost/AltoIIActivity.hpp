#ifndef AltoIIActivity_hpp
#define AltoIIActivity_hpp

#include "DiabloLights.hpp"
#include "activity/AudioActivity.hpp"
#include "activity/CountingAudioSink.hpp"
#include "activity/CountingDiskPack.hpp"
#include "activity/CountingTaskSpecificFunctions.hpp"
#include "activity/DiskActivity.hpp"
#include "activity/TaskActivity.hpp"
#include "audio/AudioDAC.hpp"
#include "audio/AudioSink.hpp"
#include "disk/DiskPack.hpp"
#include "disk/DiskUnit.hpp"
#include "microcode/Task.hpp"
#include "system/AltoHardware.hpp"

#include <vector>


class AltoIIActivity {
private:
  static const int DRIVES  = 2;
  static const int NOVA_PC = 6;

  AltoHardware* const                         _alto;
  TaskActivity                                _tasks;
  DiskActivity                                _disks[DRIVES];
  AudioActivity                               _audio;
  std::vector<CountingTaskSpecificFunctions*> _countingFunctions;
  CountingDiskPack*                           _countingPacks[DRIVES];
  CountingAudioSink*                          _countingSink;
  long long                                   _frameStartCycles;
  int                                         _frameStartNovaPC;

  void countEveryTaskButTheEmulator();

public:
  explicit AltoIIActivity(AltoHardware* alto);

  ~AltoIIActivity();

  AltoIIActivity(const AltoIIActivity&) = delete;

  AltoIIActivity& operator=(const AltoIIActivity&) = delete;

  void loadPack(DiskUnit unit, DiskPack* pack);

  void connectAudioSink(AudioDAC* dac, AudioSink* sink);

  int frameCycles() const;

  int taskCycles(Task task) const;

  int emulatorMPC() const;

  int novaPC() const;

  bool isNovaPCMoving() const;

  DiabloLights lights(DiskUnit unit) const;

  int dacSamples() const;

  void startFrame();

};


#endif
