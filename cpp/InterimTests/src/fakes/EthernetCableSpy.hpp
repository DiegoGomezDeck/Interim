#ifndef EthernetCableSpy_hpp
#define EthernetCableSpy_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "fakes/EthernetPacketWords.hpp"
#include "session/EthernetCable.hpp"

#include <stddef.h>
#include <vector>


class EthernetCableSpy : public EthernetCable {
private:
  PacketReceiver*                          _receiver;
  std::vector<std::vector<unsigned short>> _sent;
  int                                      _receivePendingCalls;
  int                                      _dropPendingCalls;

public:
  EthernetCableSpy() :
  _receiver(NULL),
  _sent(),
  _receivePendingCalls(0),
  _dropPendingCalls(0)
  {
  }

  void registerReceiver(PacketReceiver* receiver) override {
    _receiver = receiver;
  }

  void send(const EthernetPacket& packet) override {
    _sent.push_back(EthernetPacketWords::of(packet));
  }

  void receivePending() override {
    _receivePendingCalls++;
  }

  void dropPending() override {
    _dropPendingCalls++;
  }

  int dropPendingCalls() const {
    return _dropPendingCalls;
  }

  bool hasReceiver() const {
    return _receiver != NULL;
  }

  PacketReceiver* receiver() const {
    return _receiver;
  }

  int receivePendingCalls() const {
    return _receivePendingCalls;
  }

  const std::vector<std::vector<unsigned short>>& sent() const {
    return _sent;
  }

  void deliver(const std::vector<unsigned short>& words) {
    _receiver->receive(EthernetPacketWords::packetOf(words));
  }

};


#endif
