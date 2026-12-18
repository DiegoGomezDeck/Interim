#ifndef DispatchMemoryFake_hpp
#define DispatchMemoryFake_hpp

#include "cpu/DispatchMemory.hpp"

#include <map>


class DispatchMemoryFake : public DispatchMemory {
private:
  std::map<int, int> _dispatches;

public:
  DispatchMemoryFake() :
  _dispatches()
  {
  }

  void store(int address, int dispatch) {
    _dispatches[address] = dispatch;
  }

  int read(int address) const override {
    return _dispatches.count(address) == 0 ? 0 : _dispatches.at(address);
  }
};


#endif
