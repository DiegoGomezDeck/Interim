#include "EthernetHubPort.hpp"

#include "ethernet/EthernetHub.hpp"

#include <stddef.h>


EthernetHubPort::EthernetHubPort(EthernetHub* hub) :
  _hub(hub),
  _receiver(NULL)
{
}

void EthernetHubPort::registerReceiver(PacketReceiver* receiver) {
  _receiver = receiver;
}

void EthernetHubPort::send(const EthernetPacket& packet) {
  _hub->carry(packet, this);
}

void EthernetHubPort::deliver(const EthernetPacket& packet) {
  if (_receiver != NULL) {
    _receiver->receive(packet);
  }
}
