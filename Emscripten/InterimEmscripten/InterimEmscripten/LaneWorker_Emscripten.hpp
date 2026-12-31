#ifndef LaneWorker_Emscripten_hpp
#define LaneWorker_Emscripten_hpp

#include "BrowserClock_Emscripten.hpp"
#include "BrowserInput.hpp"
#include "InterimMachine_Emscripten.hpp"
#include "Room.hpp"
#include "RoomLane.hpp"
#include "Run.hpp"
#include "audio/AudioSampleBatch.hpp"
#include "disk/DiskUnit.hpp"
#include "room/AltoThreads.hpp"
#include "room/LaneTurns.hpp"
#include "room/RoomClock.hpp"
#include "room/RoomFocus.hpp"
#include "room/RoomSessions.hpp"
#include "running/RunSessions.hpp"
#include "snapshots/RoomSnapshot.hpp"

#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>


class LaneWorker_Emscripten {
private:
  using MachineMaker = std::function<std::unique_ptr<InterimMachine_Emscripten>(int machine, MillisClock* clock)>;

  BrowserClock_Emscripten                                       _browser;
  RoomClock                                                     _clock;
  const std::vector<int>                                        _roomMachines;
  const std::vector<std::unique_ptr<InterimMachine_Emscripten>> _machines;
  const RunSessions                                             _runSessions;
  const RoomSessions                                            _sessions;
  AudioSampleBatch                                              _sound;
  RoomFocus                                                     _focus;
  BrowserInput                                                  _input;
  AltoThreads                                                   _altoThreads;
  LaneTurns                                                     _turns;
  int                                                           _focused;

  static std::vector<int> roomMachinesOf(const RoomLane& lane);

  static std::vector<std::unique_ptr<InterimMachine_Emscripten>> machinesOf(const std::vector<int>& roomMachines, const MachineMaker& make, MillisClock* clock);

  static RunSessions runSessionsOf(const std::vector<std::unique_ptr<InterimMachine_Emscripten>>& machines);

  LaneWorker_Emscripten(const RoomLane& lane, bool applePlatform, const MachineMaker& make);

  static void keepPriority();

  int laneIndexOf(int roomMachine) const;

  InterimMachine_Emscripten& machine(int roomMachine) const;

  void sendCycles() const;

  void sendSound();

  void sendNoises() const;

public:
  static constexpr int NOT_FOCUSED = -1;

  LaneWorker_Emscripten(const std::string& promFolder, const std::vector<Run>& runs, const RoomLane& lane, bool applePlatform);

  LaneWorker_Emscripten(const std::string& promFolder, const Room& room, const RoomSnapshot& snapshot, const RoomLane& lane, bool applePlatform);

  LaneWorker_Emscripten(const LaneWorker_Emscripten&) = delete;

  LaneWorker_Emscripten& operator=(const LaneWorker_Emscripten&) = delete;

  ~LaneWorker_Emscripten();

  void start();

  void step();

  void focus(int roomMachine);

  void pause();

  void resume();

  void powerOff(int roomMachine);

  void powerOn(int roomMachine);

  std::optional<int> haltedMachine() const;

  RoomSnapshot snapshot();

  BrowserInput* input();

  const std::vector<unsigned char>& packImage(int roomMachine, DiskUnit unit) const;

  std::vector<unsigned char> printedPagesPDF(int roomMachine) const;

};


#endif
