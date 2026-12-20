#include "PacketDatagram.hpp"


PacketDatagram::PacketDatagram() :
  _frame(),
  _packet()
{
}

std::vector<unsigned char> PacketDatagram::bytesOf(const EthernetPacket& packet) {
  _frame.encode(packet);
  std::vector<unsigned char> datagram;
  for (int index = 0; index < _frame.length(); index++) {
    datagram.push_back((unsigned char) _frame.byteAt(index));
  }
  return datagram;
}

void PacketDatagram::deliver(const std::vector<unsigned char>& datagram, size_t bytes, PacketReceiver* receiver) {
  _frame.clear();
  for (size_t index = 0; index < bytes; index++) {
    _frame.appendByte(datagram[index]);
  }
  if (_frame.holdsPacket() && receiver != NULL) {
    _frame.decodeInto(&_packet);
    receiver->receive(_packet);
  }
}
