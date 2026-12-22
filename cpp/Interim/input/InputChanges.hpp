#ifndef InputChanges_hpp
#define InputChanges_hpp

#include "input/AltoKey.hpp"
#include "input/InputChangeKind.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"
#include "words/RingIndex.hpp"


class InputChanges {
public:
  static const int CAPACITY = 64;

private:
  static const int CHANGE_WORDS = 3;

  InputChangeKind _kinds[CAPACITY];
  AltoKey         _keys[CAPACITY];
  MouseButton     _mouseButtons[CAPACITY];
  KeysetKey       _keysetKeys[CAPACITY];
  bool            _downs[CAPACITY];
  RingIndex       _ring;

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

  bool isFirstMouseButton() const;

  bool isFirstKeysetKey() const;

  void addKey(AltoKey key, bool down);

  void addMouseButton(MouseButton button, bool down);

  void addKeysetKey(KeysetKey key, bool down);

  void applyFirstTo(InputDevices* devices);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
