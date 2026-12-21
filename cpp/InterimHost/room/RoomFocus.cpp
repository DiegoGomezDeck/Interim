#include "RoomFocus.hpp"


RoomFocus::RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker) :
  _machines(machines),
  _speaker(speaker),
  _silence(),
  _noMachine(),
  _focused(&_noMachine)
{
}

void RoomFocus::focus(int machine) {
  _focused->connectAudioSink(&_silence);
  _focused = _machines.at((size_t) machine);
  _focused->connectAudioSink(_speaker);
}

PacedInput* RoomFocus::input() {
  return _focused->input();
}
