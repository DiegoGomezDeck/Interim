#include "KeySchedule.hpp"

#include "input/KeyboardCharacters.hpp"

#include <stdexcept>


KeySchedule::KeySchedule(InputDevices* devices, long long firstCycle, int downCycles, int upCycles) :
  _devices(devices),
  _firstCycle(firstCycle),
  _downCycles(downCycles),
  _upCycles(upCycles),
  _keyCount(0),
  _nextStroke(0)
{
}

bool KeySchedule::isKeyDown(int stroke) {
  return stroke % STROKES_PER_KEY == 0;
}

long long KeySchedule::strokeCycle(int stroke) const {
  const long long keyDownCycle = _firstCycle + stroke / STROKES_PER_KEY * ((long long) _downCycles + _upCycles);
  return isKeyDown(stroke) ? keyDownCycle : keyDownCycle + _downCycles;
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
  if (_keyCount == CAPACITY) {
    throw std::logic_error("a KeySchedule holds 64 keys");
  }
  _keys[_keyCount] = key;
  _keyCount++;
}

void KeySchedule::type(const std::string& text) {
  const KeyboardCharacters keyboard;
  for (const char character : text) {
    if (!keyboard.isTypable(character) || keyboard.isShifted(character)) {
      throw std::logic_error(std::string("a KeySchedule types no '") + character + "'");
    }
    type(keyboard.keyOf(character));
  }
}

void KeySchedule::playUntil(long long cycle) {
  while (_nextStroke < _keyCount * STROKES_PER_KEY && strokeCycle(_nextStroke) <= cycle) {
    play(_nextStroke);
    _nextStroke++;
  }
}
