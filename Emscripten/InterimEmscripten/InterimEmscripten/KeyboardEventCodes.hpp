#ifndef KeyboardEventCodes_hpp
#define KeyboardEventCodes_hpp

#include "input/AltoKey.hpp"
#include "input/HIDKeyCodes.hpp"
#include "input/KeysetKey.hpp"

#include <map>
#include <string>


class KeyboardEventCodes {
private:
  static const int UNKNOWN = 0;

  const HIDKeyCodes          _keys;
  std::map<std::string, int> _usages;

  void addLetters();

  void addDigits();

  void addOthers();

  void addKeysetKeys();

  int usageOf(const std::string& code) const;

public:
  KeyboardEventCodes();

  bool isAltoKey(const std::string& code) const;

  AltoKey altoKey(const std::string& code) const;

  bool isKeysetKey(const std::string& code) const;

  KeysetKey keysetKey(const std::string& code) const;

};


#endif
