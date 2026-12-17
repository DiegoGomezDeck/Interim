#include "KeySchedule.hpp"


KeySchedule::KeySchedule(InputDevices* devices, int firstCycle) :
  _devices(devices),
  _firstCycle(firstCycle),
  _keyCount(0),
  _nextKey(0)
{
}

void KeySchedule::type(AltoKey key) {
  _keys[_keyCount] = key;
  _keyCount++;
}

void KeySchedule::playUntil(int cycle) {
  while (_nextKey < _keyCount && _firstCycle <= cycle) {
    _devices->keyDown(_keys[_nextKey]);
    _nextKey++;
  }
}
