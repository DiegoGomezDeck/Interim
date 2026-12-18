#ifndef KeyboardCharacters_hpp
#define KeyboardCharacters_hpp

#include "input/AltoKey.hpp"


class KeyboardCharacters {
public:
  static const int CHARACTERS = 0200;

private:
  AltoKey _keys[CHARACTERS];
  bool    _shifted[CHARACTERS];
  bool    _typable[CHARACTERS];

  void add(int character, AltoKey key, bool shifted);

  void addKey(int normal, int shifted, AltoKey key);

  void addLetters();

  void addDigits();

  void addPunctuation();

  void addLineEndsAndTab();

public:
  KeyboardCharacters();

  bool isTypable(int character) const;

  AltoKey keyOf(int character) const;

  bool isShifted(int character) const;

};


#endif
