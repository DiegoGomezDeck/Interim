#include "RoomFocus.hpp"


RoomFocus::RoomFocus(const std::vector<FocusableMachine*>& machines, AudioSink* speaker) :
  _machines(machines),
  _speaker(speaker),
  _silence(),
  _noMachine(),
  _focused(&_noMachine),
  _isPaused(false)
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

void RoomFocus::pause() {
  _focused->input()->pacer()->releaseAll();
  _isPaused = true;
}

void RoomFocus::resume() {
  _isPaused = false;
}

FocusableMachine* RoomFocus::listener() {
  return _isPaused ? &_noMachine : _focused;
}

PacedInput* RoomFocus::input() {
  return listener()->input();
}

Pointer* RoomFocus::pointer() {
  return listener()->pointer();
}

void RoomFocus::paste(const std::string& text) {
  _focused->input()->paste(text);
}
