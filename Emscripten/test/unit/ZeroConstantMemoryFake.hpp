#ifndef ZeroConstantMemoryFake_hpp
#define ZeroConstantMemoryFake_hpp

#include "cpu/ConstantMemory.hpp"


class ZeroConstantMemoryFake : public ConstantMemory {
public:
  unsigned short read(int address) const override {
    return 0;
  }

};


#endif
