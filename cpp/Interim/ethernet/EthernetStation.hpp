#ifndef EthernetStation_hpp
#define EthernetStation_hpp

#include "ethernet/EthernetTransceiver.hpp"


class EthernetStation {
public:
  virtual ~EthernetStation() {
  }

  virtual void plugInto(EthernetTransceiver* transceiver) = 0;

  virtual void cycle() = 0;

  virtual long long cycles() const = 0;

  virtual bool isHalted() const = 0;

};


#endif
