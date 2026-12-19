#ifndef KeyboardEventCodes_hpp
#define KeyboardEventCodes_hpp

#include "input/AltoKey.hpp"
#include "input/KeysetKey.hpp"

#include <map>
#include <string>


class KeyboardEventCodes {
private:
  std::map<std::string, AltoKey>   _altoKeys;
  std::map<std::string, KeysetKey> _keysetKeys;

  void addLetters();

  void addDigits();

  void addOthers();

  void addKeysetKeys();

public:
  KeyboardEventCodes();

  bool isAltoKey(const std::string& code) const;

  AltoKey altoKey(const std::string& code) const;

  bool isKeysetKey(const std::string& code) const;

  KeysetKey keysetKey(const std::string& code) const;

};


#endif
