#include "PacketWordArrival.hpp"

#include "ethernet/PacketTransceiver.hpp"

#include <stddef.h>


PacketWordArrival::PacketWordArrival() :
  _transceiver(NULL)
{
}

void PacketWordArrival::connect(PacketTransceiver* transceiver) {
  _transceiver = transceiver;
}

void PacketWordArrival::fire(long long skew) {
  _transceiver->wordArrived();
}
