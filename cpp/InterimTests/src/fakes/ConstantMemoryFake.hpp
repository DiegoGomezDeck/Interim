#ifndef ConstantMemoryFake_hpp
#define ConstantMemoryFake_hpp

#include "cpu/ConstantMemory.hpp"

#include <map>


class ConstantMemoryFake : public ConstantMemory {
private:
  static const unsigned short ALL_ONES = 0177777;

  std::map<int, unsigned short> _constants;

public:
  ConstantMemoryFake() :
  _constants()
  {
  }

  void store(int address, unsigned short constant) {
    _constants[address] = constant;
  }

  unsigned short read(int address) const override {
    const std::map<int, unsigned short>::const_iterator found = _constants.find(address);
    return found == _constants.end() ? ALL_ONES : found->second;
  }
};


#endif
