#ifndef OldDispatchPROMChip_hpp
#define OldDispatchPROMChip_hpp

#include "cpu/DispatchPROMChip.hpp"

#include <string>


class OldDispatchPROMChip : public DispatchPROMChip {
private:
  static const unsigned int ALL_ONES = 0xFu;

public:
  std::string prom() const;

  unsigned int dispatchOf(unsigned int dataLines) const;

};


#endif
