#ifndef AltoIMicrocodePROMs_hpp
#define AltoIMicrocodePROMs_hpp

#include "cpu/MicrocodePROMs.hpp"

#include <string>


class AltoIMicrocodePROMs : public MicrocodePROMs {
private:
  static const int PAGES            = 4;
  static const int NIBBLES_PER_WORD = 8;
  static const int NIBBLES          = 0400;
  static const int NIBBLE_BITS      = 4;

  static int page(int index);

  static int nibble(int index);

public:
  int proms() const;

  std::string prom(int index) const;

  int nibbles() const;

  int firstAddress(int index) const;

  int firstBit(int index) const;

};


#endif
