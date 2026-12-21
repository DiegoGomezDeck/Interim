#ifndef RoomFocus_hpp
#define RoomFocus_hpp

#include "audio/AudioSink.hpp"
#include "input/PacedInput.hpp"
#include "room/FocusableMachine.hpp"
#include "room/NoMachine.hpp"

#include <vector>


class RoomFocus {
private:
  NoMachine         _noMachine;
  FocusableMachine* _focused;

public:
  RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker);

  RoomFocus(const RoomFocus&) = delete;

  RoomFocus& operator=(const RoomFocus&) = delete;

  PacedInput* input();

};


#endif
