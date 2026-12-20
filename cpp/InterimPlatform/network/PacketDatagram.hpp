#ifndef PacketDatagram_hpp
#define PacketDatagram_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "ethernet/UDPEncapsulationFrame.hpp"

#include <cstddef>
#include <vector>


class PacketDatagram {
private:
  UDPEncapsulationFrame _frame;
  EthernetPacket        _packet;

public:
  PacketDatagram();

  std::vector<unsigned char> bytesOf(const EthernetPacket& packet);

  void deliver(const std::vector<unsigned char>& datagram, size_t bytes, PacketReceiver* receiver);

};


#endif
