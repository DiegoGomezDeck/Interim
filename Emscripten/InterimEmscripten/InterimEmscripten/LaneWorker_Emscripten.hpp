#ifndef LaneWorker_Emscripten_hpp
#define LaneWorker_Emscripten_hpp

#include "BrowserInput.hpp"
#include "InterimMachine_Emscripten.hpp"
#include "PostedDisplays_Emscripten.hpp"
#include "Room.hpp"
#include "RoomLane.hpp"
#include "audio/AudioSampleBatch.hpp"
#include "room/CableLane.hpp"
#include "room/CycledMachine.hpp"
#include "room/FocusableMachine.hpp"
#include "room/MachineTurns.hpp"
#include "room/RoomFocus.hpp"
#include "room/SteppedMachine.hpp"

#include <memory>
#include <string>
#include <vector>


class LaneWorker_Emscripten {
private:
  const std::vector<int>                                        _roomMachines;
  const PostedDisplays_Emscripten                               _displays;
  const std::vector<std::unique_ptr<InterimMachine_Emscripten>> _machines;
  const std::unique_ptr<CableLane>                              _cableLane;
  AudioSampleBatch                                              _sound;
  RoomFocus                                                     _focus;
  BrowserInput                                                  _input;
  MachineTurns                                                  _turns;
  int                                                           _focused;

  static std::vector<int> roomMachinesOf(const RoomLane& lane);

  static std::vector<std::unique_ptr<InterimMachine_Emscripten>> machinesOf(const std::vector<int>& roomMachines, const MachineDisplays* displays, const std::string& promFolder, const Room& room);

  std::unique_ptr<CableLane> cableLaneOf(const RoomLane& lane) const;

  std::vector<CycledMachine*> cycledMachines() const;

  std::vector<FocusableMachine*> focusableMachines() const;

  std::vector<SteppedMachine*> steppedMachines() const;

  int laneIndexOf(int roomMachine) const;

  void sendCycles() const;

  void sendSound();

public:
  static constexpr int NOT_FOCUSED = -1;

  LaneWorker_Emscripten(const std::string& promFolder, const Room& room, const RoomLane& lane, bool applePlatform);

  LaneWorker_Emscripten(const LaneWorker_Emscripten&) = delete;

  LaneWorker_Emscripten& operator=(const LaneWorker_Emscripten&) = delete;

  ~LaneWorker_Emscripten();

  void start();

  void step();

  void focus(int roomMachine);

  BrowserInput* input();

};


#endif
