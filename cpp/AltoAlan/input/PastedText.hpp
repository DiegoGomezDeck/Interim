#ifndef PastedText_hpp
#define PastedText_hpp

#include "input/AltoKey.hpp"
#include "input/InputPacer.hpp"
#include "input/KeyboardCharacters.hpp"


class PastedText {
public:
  static const int CAPACITY = 16384;

private:
  static const AltoKey SHIFT           = AltoKey::SHIFT_RIGHT;
  static const int     CARRIAGE_RETURN = 015;
  static const int     LINE_FEED       = 012;

  const KeyboardCharacters _characters;
  AltoKey                  _keys[CAPACITY];
  bool                     _shifted[CAPACITY];
  int                      _first;
  int                      _count;
  bool                     _afterCarriageReturn;

  int slot(int index) const;

  bool isFull() const;

  void addKeystroke(AltoKey key, bool shifted);

  void typeFirstOn(InputPacer* pacer) const;

  void removeFirst();

public:
  PastedText();

  bool isEmpty() const;

  void add(int character);

  void typeOn(InputPacer* pacer);

};


#endif
