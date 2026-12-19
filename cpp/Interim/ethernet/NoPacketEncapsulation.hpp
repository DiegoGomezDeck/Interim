#ifndef NoPacketEncapsulation_hpp
#define NoPacketEncapsulation_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketReceiver.hpp"


class NoPacketEncapsulation : public PacketEncapsulation {
public:
  void registerReceiver(PacketReceiver* receiver);

  void send(const EthernetPacket& packet);

};


#endif
