#ifndef DispatchPROM_hpp
#define DispatchPROM_hpp

#include "cpu/DispatchMemory.hpp"
#include "cpu/DispatchPROMChip.hpp"
#include "cpu/PROMImages.hpp"


class DispatchPROM : public DispatchMemory {
private:
  static const int          DISPATCHES        = 256;
  static const int          ADDRESS_LINES     = 8;
  static const int          ALL_ADDRESS_LINES = 0377;
  static const unsigned int NIBBLE            = 0xFu;

  int _dispatches[DISPATCHES];

  static int promAddress(int address);

public:
  DispatchPROM(const PROMImages* proms, const DispatchPROMChip* chip);

  int read(int address) const;

};


#endif
