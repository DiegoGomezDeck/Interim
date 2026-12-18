#ifndef ConstantROM_hpp
#define ConstantROM_hpp

#include "cpu/ConstantMemory.hpp"
#include "cpu/ConstantPROMs.hpp"
#include "cpu/PROMImages.hpp"


class ConstantROM : public ConstantMemory {
private:
  static const int          CONSTANTS    = 256;
  static const int          PROMS        = 4;
  static const int          ADDRESS_BITS = 8;
  static const int          NIBBLE_BITS  = 4;
  static const unsigned int NIBBLE       = 0xFu;

  unsigned short _constants[CONSTANTS];

  void assemble(const PROMImages* proms, const ConstantPROMs* constantPROMs);

  void load(const PROMImages* proms, const ConstantPROMs* constantPROMs, int prom);

  static unsigned int reversed(unsigned int nibble);

  static int promAddress(int address);

public:
  explicit ConstantROM(const PROMImages* proms);

  ConstantROM(const PROMImages* proms, const ConstantPROMs* constantPROMs);

  unsigned short read(int address) const;

};


#endif
