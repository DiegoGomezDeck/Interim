#ifndef EthernetHub_hpp
#define EthernetHub_hpp

#include "ethernet/EthernetCableEvent.hpp"
#include "ethernet/EthernetCableQueue.hpp"
#include "ethernet/EthernetPacketEnd.hpp"
#include "timing/CycleClock.hpp"

class EthernetHubPort;


class EthernetHub : public CycleClock {
public:
  static const int MAX_PORTS          = 256;
  static const int PROPAGATION_CYCLES = 1000;

private:
  static const int            NO_PORT = -1;
  static const unsigned short NO_WORD = 0;

  EthernetHubPort* _ports[MAX_PORTS];
  int              _portCount;
  long long        _cycles;
  int              _signalling;
  int              _heard;
  bool             _garbled;
  bool             _cut;
  long long        _wordBoundary;

  void carrySent();

  long long nextArrival() const;

  void carryArrivalsAt(long long cycle);

  void carryWords(long long cycle);

  void endSignals(long long cycle);

  void endSignal(int port, long long cycle);

  void startSignals(long long cycle);

  void endGarbledSignals(long long cycle);

  void endPacket(long long cycle);

  EthernetPacketEnd packetEndAt(long long cycle) const;

  bool hasSent(int port, EthernetCableEvent event, long long cycle) const;

  void tellOthers(int sender, long long cycle, EthernetCableEvent event, unsigned short word);

public:
  EthernetHub();

  void plug(EthernetHubPort* port);

  long long cycles() const;

  void endTurn(int cycles);

  bool isSilent() const;

};


#endif
