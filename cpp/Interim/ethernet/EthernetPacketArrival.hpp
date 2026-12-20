#ifndef EthernetPacketArrival_hpp
#define EthernetPacketArrival_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"

class PacketTransceiver;


class EthernetPacketArrival : public PacketReceiver {
private:
  PacketTransceiver* _transceiver;

public:
  EthernetPacketArrival();

  void connect(PacketTransceiver* transceiver);

  void receive(const EthernetPacket& packet);

};


#endif
