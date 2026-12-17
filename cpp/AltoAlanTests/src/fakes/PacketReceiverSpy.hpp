#ifndef PacketReceiverSpy_hpp
#define PacketReceiverSpy_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"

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
    std::vector<unsigned short> words;
    for (int index = 0; index < packet.length(); index++) {
      words.push_back(packet.word(index));
    }
    _received.push_back(words);
  }

  const std::vector<std::vector<unsigned short>>& received() const {
    return _received;
  }
};


#endif
