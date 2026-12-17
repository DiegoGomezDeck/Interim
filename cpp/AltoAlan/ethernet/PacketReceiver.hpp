#ifndef PacketReceiver_hpp
#define PacketReceiver_hpp

#include "ethernet/EthernetPacket.hpp"


class PacketReceiver {
public:
  virtual ~PacketReceiver() {
  }

  virtual void receive(const EthernetPacket& packet) = 0;

};


#endif
