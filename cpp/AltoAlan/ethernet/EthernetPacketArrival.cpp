#include "EthernetPacketArrival.hpp"

#include "ethernet/EthernetController.hpp"

#include <stddef.h>


EthernetPacketArrival::EthernetPacketArrival() :
  _controller(NULL)
{
}

void EthernetPacketArrival::connect(EthernetController* controller) {
  _controller = controller;
}

void EthernetPacketArrival::receive(const EthernetPacket& packet) {
  _controller->hostPacketReceived(packet);
}
