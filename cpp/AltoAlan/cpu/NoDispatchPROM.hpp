#ifndef NoDispatchPROM_hpp
#define NoDispatchPROM_hpp

#include "cpu/DispatchMemory.hpp"


class NoDispatchPROM : public DispatchMemory {
public:
  int read(int address) const;

};


#endif
