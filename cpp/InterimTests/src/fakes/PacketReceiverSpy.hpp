#ifndef PacketReceiverSpy_hpp
#define PacketReceiverSpy_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "fakes/EthernetPacketWords.hpp"

#include <vector>


class PacketReceiverSpy : public PacketReceiver {
private:
  std::vector<std::vector<unsigned short>> _received;

public:
  PacketReceiverSpy() :
  _received()
  {
  }

  void receive(const EthernetPacket& packet) override {
    _received.push_back(EthernetPacketWords::of(packet));
  }

  const std::vector<std::vector<unsigned short>>& received() const {
    return _received;
  }
};


#endif
