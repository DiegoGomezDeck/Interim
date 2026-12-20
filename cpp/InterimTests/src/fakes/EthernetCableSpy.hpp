#ifndef EthernetCableSpy_hpp
#define EthernetCableSpy_hpp

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/PacketReceiver.hpp"
#include "session/EthernetCable.hpp"

#include <stddef.h>
#include <vector>


class EthernetCableSpy : public EthernetCable {
private:
  PacketReceiver*                          _receiver;
  std::vector<std::vector<unsigned short>> _sent;
  int                                      _receivePendingCalls;

public:
  EthernetCableSpy() :
  _receiver(NULL),
  _sent(),
  _receivePendingCalls(0)
  {
  }

  void registerReceiver(PacketReceiver* receiver) override {
    _receiver = receiver;
  }

  void send(const EthernetPacket& packet) override {
    std::vector<unsigned short> words;
    for (int index = 0; index < packet.length(); index++) {
      words.push_back(packet.word(index));
    }
    _sent.push_back(words);
  }

  void receivePending() override {
    _receivePendingCalls++;
  }

  bool hasReceiver() const {
    return _receiver != NULL;
  }

  int receivePendingCalls() const {
    return _receivePendingCalls;
  }

  const std::vector<std::vector<unsigned short>>& sent() const {
    return _sent;
  }

  void deliver(const std::vector<unsigned short>& words) {
    EthernetPacket packet;
    for (unsigned short word : words) {
      packet.append(word);
    }
    _receiver->receive(packet);
  }

};


#endif
