#ifndef NoEthernetCable_hpp
#define NoEthernetCable_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "session/EthernetCable.hpp"


class NoEthernetCable : public EthernetCable {
public:
  void registerReceiver(PacketReceiver* receiver) override;

  void send(const EthernetPacket& packet) override;

  void receivePending() override;

  void dropPending() override;

};


#endif
