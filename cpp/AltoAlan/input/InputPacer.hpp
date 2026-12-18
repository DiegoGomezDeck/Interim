#ifndef InputPacer_hpp
#define InputPacer_hpp

#include "input/AltoKey.hpp"
#include "input/InputChanges.hpp"
#include "input/InputDevices.hpp"
#include "input/Keyboard.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "timing/Scheduler.hpp"


class InputPacer {
private:
  static const long long NANOSECONDS_PER_SECOND = 1000000000;
  static const long long FIELDS_PER_SECOND      = 60;
  static const long long FIELD_CYCLES           = NANOSECONDS_PER_SECOND / FIELDS_PER_SECOND / Scheduler::CYCLE_NANOSECONDS;
  static const long long HOLD_FIELDS            = 2;
  static const int       MOUSE_BUTTONS          = 3;
  static const int       KEYSET_KEYS            = 5;

public:
  static const long long HOLD_CYCLES = HOLD_FIELDS * FIELD_CYCLES;

private:
  InputDevices* const _devices;
  InputChanges        _changes;
  long long           _heldCycles;
  bool                _keysDown[Keyboard::KEY_COUNT];
  bool                _mouseButtonsDown[MOUSE_BUTTONS];
  bool                _keysetKeysDown[KEYSET_KEYS];

  bool isHolding() const;

  void applyFirstChange();

  void applyDueChange();

  void makeRoom();

  void changeKey(AltoKey key, bool down);

  void changeMouseButton(MouseButton button, bool down);

  void changeKeysetKey(KeysetKey key, bool down);

public:
  explicit InputPacer(InputDevices* devices);

  void keyDown(AltoKey key);

  void keyUp(AltoKey key);

  void mouseButtonDown(MouseButton button);

  void mouseButtonUp(MouseButton button);

  void keysetKeyDown(KeysetKey key);

  void keysetKeyUp(KeysetKey key);

  void mouseMoved(int dx, int dy);

  void elapse(int cycles);

  bool hasWaitingChanges() const;

  bool isAnyKeyDown() const;

};


#endif
