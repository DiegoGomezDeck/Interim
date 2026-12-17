#ifndef ConstantROM_hpp
#define ConstantROM_hpp

#include "cpu/ConstantMemory.hpp"
#include "cpu/PROMImages.hpp"

#include <string>


class ConstantROM : public ConstantMemory {
private:
  static const int            CONSTANTS    = 256;
  static const int            ADDRESS_BITS = 8;
  static const int            NIBBLE_BITS  = 4;
  static const unsigned int   NIBBLE       = 0xFu;
  static const unsigned short ALL_ONES     = 0177777;
  static const int            BUS_0_TO_3   = 0;
  static const int            BUS_4_TO_7   = 4;
  static const int            BUS_8_TO_11  = 8;
  static const int            BUS_12_TO_15 = 12;

  unsigned short _constants[CONSTANTS];

  void load(const PROMImages* proms, const std::string& prom, int firstBit);

  static unsigned int reversed(unsigned int nibble);

  static int promAddress(int address);

public:
  explicit ConstantROM(const PROMImages* proms);

  unsigned short read(int address) const;

};


#endif
