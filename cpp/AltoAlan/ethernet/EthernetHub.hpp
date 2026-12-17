#ifndef EthernetHub_hpp
#define EthernetHub_hpp

#include "ethernet/EthernetPacket.hpp"

class EthernetHubPort;


class EthernetHub {
private:
  static const int MAX_PORTS = 256;

  EthernetHubPort* _ports[MAX_PORTS];
  int              _portCount;

public:
  EthernetHub();

  void plug(EthernetHubPort* port);

  void carry(const EthernetPacket& packet, const EthernetHubPort* sender);

};


#endif
