#ifndef KeySchedule_hpp
#define KeySchedule_hpp

#include "input/AltoKey.hpp"
#include "input/InputDevices.hpp"

#include <string>


class KeySchedule {
public:
  static const int CAPACITY = 64;

private:
  static const int STROKES_PER_KEY = 2;

  InputDevices* const _devices;
  const long long     _firstCycle;
  const int           _downCycles;
  const int           _upCycles;
  AltoKey             _keys[CAPACITY];
  int                 _keyCount;
  int                 _nextStroke;

  static bool isKeyDown(int stroke);

  long long strokeCycle(int stroke) const;

  void play(int stroke);

public:
  KeySchedule(InputDevices* devices, long long firstCycle, int downCycles, int upCycles);

  void type(AltoKey key);

  void type(const std::string& text);

  void playUntil(long long cycle);

};


#endif
