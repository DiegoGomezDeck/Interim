#include "EthernetHub.hpp"

#include "ethernet/EthernetHubPort.hpp"

#include <stddef.h>
#include <stdexcept>


EthernetHub::EthernetHub() :
  _portCount(0)
{
  for (int port = 0; port < MAX_PORTS; port++) {
    _ports[port] = NULL;
  }
}

void EthernetHub::plug(EthernetHubPort* port) {
  if (_portCount == MAX_PORTS) {
    throw std::logic_error("no free port on the hub");
  }
  _ports[_portCount] = port;
  _portCount++;
}

void EthernetHub::carry(const EthernetPacket& packet, const EthernetHubPort* sender) {
  for (int port = 0; port < _portCount; port++) {
    if (_ports[port] != sender) {
      _ports[port]->deliver(packet);
    }
  }
}
