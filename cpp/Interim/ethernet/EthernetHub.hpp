#ifndef EthernetHub_hpp
#define EthernetHub_hpp

#include "timing/CycleClock.hpp"

class EthernetHubPort;


class EthernetHub : public CycleClock {
public:
  static const int PROPAGATION_CYCLES = 1;

private:
  static const int MAX_PORTS = 256;

  EthernetHubPort* _ports[MAX_PORTS];
  int              _portCount;
  long long        _cycles;
  EthernetHubPort* _heard;

  void carryHeardSignal();

  void hearNewSignal();

  void startCarrierAtReceivers();

  void carryWordToReceivers(unsigned short word);

  void endCarrierAtReceivers();

public:
  EthernetHub();

  void plug(EthernetHubPort* port);

  long long cycles() const;

  void cycle();

  bool carrierAt(const EthernetHubPort* port) const;

};


#endif
