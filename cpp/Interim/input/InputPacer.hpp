#ifndef InputPacer_hpp
#define InputPacer_hpp

#include "input/AltoKey.hpp"
#include "input/InputChanges.hpp"
#include "input/InputDevices.hpp"
#include "input/InputObserver.hpp"
#include "input/KeySettling.hpp"
#include "input/Keyboard.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "input/NoInputObserver.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class InputPacer {
private:
  static const int MOUSE_BUTTONS = 3;
  static const int KEYSET_KEYS   = 5;

public:
  static const long long HOLD_CYCLES              = InputChanges::KEY_HOLD_CYCLES;
  static const long long MOUSE_BUTTON_HOLD_CYCLES = InputChanges::MOUSE_BUTTON_HOLD_CYCLES;
  static const long long KEYSET_KEY_HOLD_CYCLES   = InputChanges::KEYSET_KEY_HOLD_CYCLES;

private:
  InputDevices* const _devices;
  InputChanges        _changes;
  KeySettling         _keySettling;
  long long           _holdCycles;
  long long           _heldCycles;
  bool                _keysDown[Keyboard::KEY_COUNT];
  bool                _mouseButtonsDown[MOUSE_BUTTONS];
  bool                _keysetKeysDown[KEYSET_KEYS];
  NoInputObserver     _noObserver;
  InputObserver*      _observer;

  bool isHolding() const;

  void applyFirstChange();

  void applyDueChange();

  void makeRoom();

  void changeKey(AltoKey key, bool down);

  void changeMouseButton(MouseButton button, bool down);

  void changeKeysetKey(KeysetKey key, bool down);

public:
  explicit InputPacer(InputDevices* devices);

  void connect(InputObserver* observer);

  void keyDown(AltoKey key);

  void keyUp(AltoKey key);

  void mouseButtonDown(MouseButton button);

  void mouseButtonUp(MouseButton button);

  void mouseButtonClicked(MouseButton button);

  void keysetKeyDown(KeysetKey key);

  void keysetKeyUp(KeysetKey key);

  void releaseAll();

  void elapse(int cycles);

  bool hasWaitingChanges() const;

  bool isAtRest() const;

  bool isAnyKeyDown() const;

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
