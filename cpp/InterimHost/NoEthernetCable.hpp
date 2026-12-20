#ifndef NoEthernetCable_hpp
#define NoEthernetCable_hpp

#include "EthernetCable.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"


class NoEthernetCable : public EthernetCable {
public:
  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

};


#endif
