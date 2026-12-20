#ifndef ROSAdapterFake_hpp
#define ROSAdapterFake_hpp

#include "orbit/ROSInterface.hpp"


class ROSAdapterFake : public ROSInterface {
private:
  static const int NIBBLE = 017;

public:
  int statusNibble(int address) const override {
    return address & NIBBLE;
  }

};


#endif
