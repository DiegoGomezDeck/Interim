#include "RoomFocus.hpp"


RoomFocus::RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink*) :
  _machines(machines),
  _noMachine(),
  _focused(&_noMachine)
{
}

void RoomFocus::focus(int machine) {
  _focused = _machines.at((size_t) machine);
}

PacedInput* RoomFocus::input() {
  return _focused->input();
}
