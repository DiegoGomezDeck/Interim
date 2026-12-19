#ifndef InputChanges_hpp
#define InputChanges_hpp

#include "input/AltoKey.hpp"
#include "input/InputChangeKind.hpp"
#include "input/InputDevices.hpp"
#include "input/KeysetKey.hpp"
#include "input/MouseButton.hpp"


class InputChanges {
public:
  static const int CAPACITY = 64;

private:
  InputChangeKind _kinds[CAPACITY];
  AltoKey         _keys[CAPACITY];
  MouseButton     _mouseButtons[CAPACITY];
  KeysetKey       _keysetKeys[CAPACITY];
  bool            _downs[CAPACITY];
  int             _first;
  int             _count;

  int slot(int index) const;

  int addSlot(InputChangeKind kind, bool down);

  void removeFirst();

  void applyKeyTo(InputDevices* devices) const;

  void applyMouseButtonTo(InputDevices* devices) const;

  void applyKeysetKeyTo(InputDevices* devices) const;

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

};


#endif
