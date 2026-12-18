#ifndef InputPacer_hpp
#define InputPacer_hpp

#include "input/AltoKey.hpp"
#include "input/InputChanges.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "timing/Scheduler.hpp"


class InputPacer {
private:
  static const long long NANOSECONDS_PER_SECOND = 1000000000;
  static const long long FIELDS_PER_SECOND      = 60;
  static const long long FIELD_CYCLES           = NANOSECONDS_PER_SECOND / FIELDS_PER_SECOND / Scheduler::CYCLE_NANOSECONDS;
  static const long long HOLD_FIELDS            = 2;

public:
  static const long long HOLD_CYCLES = HOLD_FIELDS * FIELD_CYCLES;

private:
  InputDevices* const _devices;
  InputChanges        _changes;
  long long           _heldCycles;

  bool isHolding() const;

  void applyDueChange();

public:
  explicit InputPacer(InputDevices* devices);

  void keyDown(AltoKey key);

  void keyUp(AltoKey key);

  void mouseButtonDown(MouseButton button);

  void mouseButtonUp(MouseButton button);

  void keysetKeyDown(KeysetKey key);

  void keysetKeyUp(KeysetKey key);

  void elapse(int cycles);

};


#endif
