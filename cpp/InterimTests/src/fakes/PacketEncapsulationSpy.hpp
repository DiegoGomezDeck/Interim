#ifndef PacketEncapsulationSpy_hpp
#define PacketEncapsulationSpy_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketEncapsulation.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "fakes/EthernetPacketWords.hpp"

#include <stddef.h>
#include <vector>


class PacketEncapsulationSpy : public PacketEncapsulation {
private:
  PacketReceiver*                          _receiver;
  std::vector<std::vector<unsigned short>> _sent;

public:
  PacketEncapsulationSpy() :
  _receiver(NULL),
  _sent()
  {
  }

  void registerReceiver(PacketReceiver* receiver) override {
    _receiver = receiver;
  }

  void send(const EthernetPacket& packet) override {
    _sent.push_back(EthernetPacketWords::of(packet));
  }

  bool hasReceiver() const {
    return _receiver != NULL;
  }

  const std::vector<std::vector<unsigned short>>& sent() const {
    return _sent;
  }

  void deliver(const std::vector<unsigned short>& words) {
    _receiver->receive(EthernetPacketWords::packetOf(words));
  }
};


#endif
