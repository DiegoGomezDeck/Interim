#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "fakes/PacketReceiverSpy.hpp"
#include "network/PeerCable.hpp"

#include <chrono>
#include <thread>
#include <vector>


static const char* const LOOPBACK          = "127.0.0.1";
static const int         ANY_FREE_PORT     = 0;
static const int         MAX_RECEIVE_WAITS = 100;

static EthernetPacket packetOf(const std::vector<unsigned short>& words) {
  EthernetPacket packet;
  for (unsigned short word : words) {
    packet.append(word);
  }
  return packet;
}

static void receiveFor(PeerCable& cable, const PacketReceiverSpy& receiver, size_t packets) {
  for (int wait = 0; wait < MAX_RECEIVE_WAITS && receiver.received().size() < packets; wait++) {
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    cable.receivePending();
  }
}

TEST_CASE("PeerCable sends a packet as a ContrAlto 2 datagram to the peer it joined, whose PeerCable delivers it to its receiver, over 127.0.0.1") {
  const std::vector<unsigned short> words = {0001042, 0000602, 0123456};
  PeerCable                         sending(ANY_FREE_PORT);
  PeerCable                         receiving(ANY_FREE_PORT);
  PacketReceiverSpy                 receiver;
  receiving.registerReceiver(&receiver);
  sending.joinPeer("receiving", LOOPBACK, receiving.localPort());
  sending.send(packetOf(words));
  receiveFor(receiving, receiver, 1);
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == words);
}
