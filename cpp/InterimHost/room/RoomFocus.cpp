#include "RoomFocus.hpp"


RoomFocus::RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker) :
  _machines(machines),
  _speaker(speaker),
  _silence(),
  _noMachine(),
  _focused(&_noMachine)
{
  if (isRoomOfOne()) {
    focus(0);
  }
}

void RoomFocus::focus(int machine) {
  focusOn(_machines.at((size_t) machine));
}

void RoomFocus::overview() {
  focusOn(&_noMachine);
}

bool RoomFocus::isRoomOfOne() const {
  return _machines.size() == 1;
}

void RoomFocus::focusOn(FocusableMachine* machine) {
  _focused->input()->pacer()->releaseAll();
  _focused->connectAudioSink(&_silence);
  _focused = machine;
  _focused->connectAudioSink(_speaker);
}

PacedInput* RoomFocus::input() {
  return _focused->input();
}

Pointer* RoomFocus::pointer() {
  return _focused->pointer();
}
