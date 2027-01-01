#ifndef Keyboard_hpp
#define Keyboard_hpp

#include "input/AltoKey.hpp"
#include "input/KeyboardReadObserver.hpp"
#include "input/NoKeyboardReadObserver.hpp"
#include "snapshot/SnapshotReader.hpp"
#include "snapshot/SnapshotWriter.hpp"


class Keyboard {
public:
  static const int WORDS     = 4;
  static const int KEY_COUNT = 61;

private:
  static const int KBDAD = 0177034;

  int                    _wordOf[KEY_COUNT];
  int                    _bitOf[KEY_COUNT];
  unsigned short         _depressed[WORDS];
  NoKeyboardReadObserver _noObserver;
  KeyboardReadObserver*  _observer;

  void place(AltoKey key, int word, int bit);

  unsigned short maskOf(AltoKey key) const;

public:
  Keyboard();

  Keyboard(const Keyboard&) = delete;

  Keyboard& operator=(const Keyboard&) = delete;

  void connect(KeyboardReadObserver* observer);

  int wordOf(AltoKey key) const;

  static bool isKBDAD(int address);

  unsigned short read(int address) const;

  void press(AltoKey key);

  void release(AltoKey key);

  void saveTo(SnapshotWriter* writer) const;

  void restoreFrom(SnapshotReader* reader);

};


#endif
