#ifndef EthernetController_hpp
#define EthernetController_hpp

#include "cpu/EthernetInterface.hpp"
#include "cpu/PriorityEncoder.hpp"


class EthernetController : public EthernetInterface {
private:
  static const int UNDRIVEN_BUS_0_TO_7 = 0177400;
  static const int IOCMD_BITS          = 3;

  PriorityEncoder* const _wakeups;
  const int              _hostAddress;
  int                    _iocmd;

public:
  EthernetController(PriorityEncoder* wakeups, int hostAddress);

  unsigned short rsnf() const;

  void startf(unsigned short bus);

  int iocmd() const;

};


#endif
