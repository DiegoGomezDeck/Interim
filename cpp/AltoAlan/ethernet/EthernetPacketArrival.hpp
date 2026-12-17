#ifndef EthernetPacketArrival_hpp
#define EthernetPacketArrival_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"

class EthernetController;


class EthernetPacketArrival : public PacketReceiver {
private:
  EthernetController* _controller;

public:
  EthernetPacketArrival();

  void connect(EthernetController* controller);

  void receive(const EthernetPacket& packet);

};


#endif
