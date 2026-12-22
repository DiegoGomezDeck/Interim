#ifndef EthernetHub_hpp
#define EthernetHub_hpp

#include "timing/CycleClock.hpp"

class EthernetHubPort;


class EthernetHub : public CycleClock {
public:
  static const int MAX_PORTS          = 256;
  static const int PROPAGATION_CYCLES = 1;

private:
  EthernetHubPort* _ports[MAX_PORTS];
  int              _portCount;
  long long        _cycles;
  EthernetHubPort* _heard;
  bool             _garbled;
  bool             _busy;

  void carryWords();

  void endHeardSignal();

  void hearNewSignals();

  void endGarbledSignals();

  void detectCollisions();

  bool isAnyPortSignalling() const;

  bool isAnyPortBusy() const;

  void startCarrierAtReceivers();

  void carryWordToReceivers(unsigned short word);

  void endCarrierAtReceivers();

public:
  EthernetHub();

  void plug(EthernetHubPort* port);

  long long cycles() const;

  void cycle();

  void transmissionStarted();

  bool isBusy() const;

  bool carrierAt(const EthernetHubPort* port) const;

};


#endif
