#ifndef AllOnesConstantMemoryFake_hpp
#define AllOnesConstantMemoryFake_hpp

#include "cpu/ConstantMemory.hpp"


class AllOnesConstantMemoryFake : public ConstantMemory {
public:
  unsigned short read(int address) const override {
    return 0177777;
  }

};


#endif
