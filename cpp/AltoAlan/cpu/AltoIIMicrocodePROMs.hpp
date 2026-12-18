#ifndef AltoIIMicrocodePROMs_hpp
#define AltoIIMicrocodePROMs_hpp

#include "cpu/MicrocodePROMs.hpp"

#include <string>


class AltoIIMicrocodePROMs : public MicrocodePROMs {
private:
  static const int PROMS       = 8;
  static const int NIBBLES     = 1024;
  static const int NIBBLE_BITS = 4;

public:
  int proms() const;

  std::string prom(int index) const;

  int nibbles() const;

  int firstAddress(int index) const;

  int firstBit(int index) const;

};


#endif
