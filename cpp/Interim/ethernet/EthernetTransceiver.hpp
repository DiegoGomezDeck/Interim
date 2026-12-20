#ifndef EthernetTransceiver_hpp
#define EthernetTransceiver_hpp


class EthernetTransceiver {
public:
  virtual ~EthernetTransceiver() {
  }

  virtual void transmit(unsigned short word) = 0;

  virtual void endTransmission() = 0;

  virtual void abortTransmission() = 0;

};


#endif
