#ifndef KeySettling_hpp
#define KeySettling_hpp

#include "input/AltoKey.hpp"
#include "input/Keyboard.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"


class KeySettling {
public:
  static const long long SETTLED_CYCLES = 6 * AltoTiming::FIELD_CYCLES;

private:
  static const int SETTLING_WORDS = 2;

  long long _cycles;
  long long _settledAt[Keyboard::KEY_COUNT];
  long long _keysSettledAt;
  long long _modifiersSettledAt;

  static bool isModifier(AltoKey key);

  int settlingCycles(int key) const;

  void settleAt(AltoKey key, long long cycle);

public:
  KeySettling();

  void keyChanged(AltoKey key);

  bool isReadyFor(AltoKey key) const;

  bool isAtRest() const;

  void elapse(int cycles);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
