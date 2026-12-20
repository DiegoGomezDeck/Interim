#include "EthernetPacketArrival.hpp"

#include "ethernet/PacketTransceiver.hpp"

#include <stddef.h>


EthernetPacketArrival::EthernetPacketArrival() :
  _transceiver(NULL)
{
}

void EthernetPacketArrival::connect(PacketTransceiver* transceiver) {
  _transceiver = transceiver;
}

void EthernetPacketArrival::receive(const EthernetPacket& packet) {
  _transceiver->packetArrived(packet);
}
