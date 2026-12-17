#ifndef Bus_hpp
#define Bus_hpp

#include "cpu/BusSource.hpp"


class Bus {
private:
  static const unsigned short ZERO     = 0;
  static const unsigned short ALL_ONES = 0xFFFF;

public:
  unsigned short drive(BusSource bs, unsigned short r) const;

};


#endif
