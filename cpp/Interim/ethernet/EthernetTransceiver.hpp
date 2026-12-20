#ifndef EthernetTransceiver_hpp
#define EthernetTransceiver_hpp

#include "ethernet/EthernetTransceiverObserver.hpp"


class EthernetTransceiver {
public:
  virtual ~EthernetTransceiver() {
  }

  virtual void attach(EthernetTransceiverObserver* observer) = 0;

  virtual bool carrier() const = 0;

  virtual void transmit(unsigned short word) = 0;

  virtual void endTransmission() = 0;

  virtual void abortTransmission() = 0;

};


#endif
