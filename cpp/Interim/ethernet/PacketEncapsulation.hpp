#ifndef PacketEncapsulation_hpp
#define PacketEncapsulation_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"


class PacketEncapsulation {
public:
  virtual ~PacketEncapsulation() {
  }

  virtual void registerReceiver(PacketReceiver* receiver) = 0;

  virtual void send(const EthernetPacket& packet) = 0;

};


#endif
