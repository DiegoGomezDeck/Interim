#ifndef IOAreaSpy_hpp
#define IOAreaSpy_hpp

#include "memory/IOArea.hpp"

#include <vector>


class IOAreaSpy : public IOArea {
private:
  std::vector<int>* const _addressesRead;

public:
  explicit IOAreaSpy(std::vector<int>* addressesRead) :
  _addressesRead(addressesRead)
  {
  }

  unsigned short read(int address) const override {
    _addressesRead->push_back(address);
    return 0;
  }

  void write(int address, unsigned short word) override {
  }
};


#endif
