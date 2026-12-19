#ifndef EthernetHubPort_hpp
#define EthernetHubPort_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketReceiver.hpp"

class EthernetHub;


class EthernetHubPort : public PacketEncapsulation {
private:
  EthernetHub* const _hub;
  PacketReceiver*    _receiver;

public:
  explicit EthernetHubPort(EthernetHub* hub);

  void registerReceiver(PacketReceiver* receiver);

  void send(const EthernetPacket& packet);

  void deliver(const EthernetPacket& packet);

};


#endif
