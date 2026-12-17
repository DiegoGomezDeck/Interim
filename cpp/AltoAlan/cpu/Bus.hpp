#ifndef Bus_hpp
#define Bus_hpp

#include "cpu/BusSource.hpp"


class Bus {
private:
  static const unsigned short ZERO       = 0;
  static const unsigned short ALL_ONES   = 0xFFFF;
  static const unsigned short IDLE_MOUSE = 0177760;

public:
  unsigned short drive(BusSource bs, unsigned short r) const;

};


#endif
