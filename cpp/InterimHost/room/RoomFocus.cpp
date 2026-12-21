#include "RoomFocus.hpp"


RoomFocus::RoomFocus(const std::vector<FocusableMachine*>&, AudioSink*) :
  _noMachine(),
  _focused(&_noMachine)
{
}

PacedInput* RoomFocus::input() {
  return _focused->input();
}
