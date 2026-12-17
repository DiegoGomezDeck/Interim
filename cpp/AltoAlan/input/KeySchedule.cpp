#include "KeySchedule.hpp"


KeySchedule::KeySchedule(InputDevices* devices, int firstCycle, int downCycles) :
  _devices(devices),
  _firstCycle(firstCycle),
  _downCycles(downCycles),
  _keyCount(0),
  _nextStroke(0)
{
}

bool KeySchedule::isKeyDown(int stroke) {
  return stroke % STROKES_PER_KEY == 0;
}

int KeySchedule::strokeCycle(int stroke) const {
  return isKeyDown(stroke) ? _firstCycle : _firstCycle + _downCycles;
}

void KeySchedule::play(int stroke) {
  const AltoKey key = _keys[stroke / STROKES_PER_KEY];
  if (isKeyDown(stroke)) {
    _devices->keyDown(key);
    return;
  }
  _devices->keyUp(key);
}

void KeySchedule::type(AltoKey key) {
  _keys[_keyCount] = key;
  _keyCount++;
}

void KeySchedule::playUntil(int cycle) {
  while (_nextStroke < _keyCount * STROKES_PER_KEY && strokeCycle(_nextStroke) <= cycle) {
    play(_nextStroke);
    _nextStroke++;
  }
}
