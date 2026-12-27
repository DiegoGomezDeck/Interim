#ifndef InputChanges_hpp
#define InputChanges_hpp

#include "input/AltoKey.hpp"
#include "input/InputChangeKind.hpp"
#include "input/InputDevices.hpp"
#include "input/KeySettling.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "timing/AltoTiming.hpp"
#include "words/RingIndex.hpp"


class InputChanges {
public:
  static const int       CAPACITY                 = 256;
  static const long long KEY_HOLD_CYCLES          = 2 * AltoTiming::FIELD_CYCLES;
  static const long long MOUSE_BUTTON_HOLD_CYCLES = 12 * AltoTiming::FIELD_CYCLES;
  static const long long KEYSET_KEY_HOLD_CYCLES   = 6 * AltoTiming::FIELD_CYCLES;

private:
  static const int CHANGE_WORDS = 3;

  InputChangeKind _kinds[CAPACITY];
  AltoKey         _keys[CAPACITY];
  MouseButton     _mouseButtons[CAPACITY];
  KeysetKey       _keysetKeys[CAPACITY];
  bool            _downs[CAPACITY];
  RingIndex       _ring;

  bool isFirstAKey() const;

  int addSlot(InputChangeKind kind, bool down);

  void applyKeyTo(InputDevices* devices) const;

  void applyMouseButtonTo(InputDevices* devices) const;

  void applyKeysetKeyTo(InputDevices* devices) const;

  int changedAt(int slot) const;

  void addChange(InputChangeKind kind, bool down, int changed);

public:
  InputChanges();

  bool isEmpty() const;

  bool isFull() const;

  long long firstHoldCycles() const;

  bool isFirstReadyIn(const KeySettling& settling) const;

  void settleFirstIn(KeySettling* settling) const;

  void addKey(AltoKey key, bool down);

  void addMouseButton(MouseButton button, bool down);

  void addKeysetKey(KeysetKey key, bool down);

  void applyFirstTo(InputDevices* devices);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
