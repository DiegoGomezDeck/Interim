#ifndef KeySchedule_hpp
#define KeySchedule_hpp

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"


class KeySchedule {
public:
  static const int CAPACITY = 64;

private:
  InputDevices* const _devices;
  const int           _firstCycle;
  AltoKey             _keys[CAPACITY];
  int                 _keyCount;
  int                 _nextKey;

public:
  KeySchedule(InputDevices* devices, int firstCycle);

  void type(AltoKey key);

  void playUntil(int cycle);

};


#endif
