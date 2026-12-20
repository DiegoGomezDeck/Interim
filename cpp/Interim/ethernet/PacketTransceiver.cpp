#include "PacketTransceiver.hpp"


PacketTransceiver::PacketTransceiver() :
  _noEncapsulation(),
  _encapsulation(&_noEncapsulation),
  _outgoingPacket()
{
}

void PacketTransceiver::connect(PacketEncapsulation* encapsulation) {
  _encapsulation = encapsulation;
}

void PacketTransceiver::transmit(unsigned short word) {
  _outgoingPacket.append(word);
}

void PacketTransceiver::endTransmission() {
  _outgoingPacket.removeLast();
  _encapsulation->send(_outgoingPacket);
  _outgoingPacket.clear();
}

void PacketTransceiver::abortTransmission() {
  _outgoingPacket.clear();
}
