#ifndef NewDispatchPROMChip_hpp
#define NewDispatchPROMChip_hpp

#include "cpu/DispatchPROMChip.hpp"

#include <string>


class NewDispatchPROMChip : public DispatchPROMChip {
private:
  static const int          DATA_LINES = 4;
  static const unsigned int ALL_ONES   = 0xFu;

public:
  std::string prom() const;

  unsigned int dispatchOf(unsigned int dataLines) const;

};


#endif
