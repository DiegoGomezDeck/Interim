#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "fakes/CableObserverSpy.hpp"
#include "fakes/EthernetPacketWords.hpp"
#include "fakes/FailingSocketCalls.hpp"
#include "fakes/PacketReceiverSpy.hpp"
#include "network/UDPEncapsulation.hpp"
#include "session/EthernetCable.hpp"

#include <chrono>
#include <fcntl.h>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>


static const char* const LOOPBACK          = "127.0.0.1";
static const int         ANY_FREE_PORT     = 0;
static const int         DISCARD_PORT      = 9;
static const int         MAX_RECEIVE_WAITS = 100;

class UnreadableFlagsSocketCalls : public SocketCalls {
public:
  int fcntl(int, int command, int) const override {
    return command == F_GETFL ? -1 : 0;
  }

};

static int freePort() {
  const UDPEncapsulation probe(ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT);
  return probe.localPort();
}

static void receiveFor(UDPEncapsulation& encapsulation, const PacketReceiverSpy& receiver, size_t packets) {
  for (int wait = 0; wait < MAX_RECEIVE_WAITS && receiver.received().size() < packets; wait++) {
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    encapsulation.receivePending();
  }
}

TEST_CASE("UDPEncapsulation sends a packet as a ContrAlto 2 datagram that another UDPEncapsulation delivers to its receiver, over 127.0.0.1") {
  const std::vector<unsigned short> words = {0001042, 0000602, 0123456};
  UDPEncapsulation                  receiving(ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT);
  UDPEncapsulation                  sending(ANY_FREE_PORT, LOOPBACK, LOOPBACK, receiving.localPort());
  PacketReceiverSpy                 receiver;
  receiving.registerReceiver(&receiver);
  sending.send(EthernetPacketWords::packetOf(words));
  receiveFor(receiving, receiver, 1);
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == words);
}

TEST_CASE("UDPEncapsulation is an EthernetCable, whose receivePending a session calls before each frame to deliver the packets waiting on the socket") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  UDPEncapsulation                  receiving(ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT);
  UDPEncapsulation                  sending(ANY_FREE_PORT, LOOPBACK, LOOPBACK, receiving.localPort());
  EthernetCable* const              cable = &receiving;
  PacketReceiverSpy                 receiver;
  cable->registerReceiver(&receiver);
  sending.send(EthernetPacketWords::packetOf(words));
  for (int wait = 0; wait < MAX_RECEIVE_WAITS && receiver.received().empty(); wait++) {
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    cable->receivePending();
  }
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == words);
}

TEST_CASE("UDPEncapsulation drops the datagrams it sent itself, as ContrAlto 2 drops the broadcasts from its own address, and delivers the others") {
  const std::vector<unsigned short> own    = {0001042};
  const std::vector<unsigned short> others = {0001043};
  const int                         port   = freePort();
  UDPEncapsulation                  self(port, LOOPBACK, LOOPBACK, port);
  UDPEncapsulation                  other(ANY_FREE_PORT, LOOPBACK, LOOPBACK, port);
  PacketReceiverSpy                 receiver;
  self.registerReceiver(&receiver);
  self.send(EthernetPacketWords::packetOf(own));
  other.send(EthernetPacketWords::packetOf(others));
  receiveFor(self, receiver, 1);
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == others);
}

TEST_CASE("UDPEncapsulation refuses a socket that cannot broadcast, as every datagram it sends is a broadcast for ContrAlto 2") {
  const FailingSocketCalls calls("setsockopt");
  CHECK_THROWS_WITH_AS(UDPEncapsulation(calls, ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT), "no UDP broadcast", std::runtime_error);
}

TEST_CASE("UDPEncapsulation refuses a socket it cannot make non-blocking, as receivePending would then stop the frame loop") {
  const FailingSocketCalls calls("fcntl F_SETFL");
  CHECK_THROWS_WITH_AS(UDPEncapsulation(calls, ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT), "no non-blocking UDP socket", std::runtime_error);
}

TEST_CASE("UDPEncapsulation refuses a socket whose flags it cannot read, instead of setting them from the error") {
  const UnreadableFlagsSocketCalls calls;
  CHECK_THROWS_WITH_AS(UDPEncapsulation(calls, ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT), "no non-blocking UDP socket", std::runtime_error);
}

TEST_CASE("UDPEncapsulation refuses a socket whose bound port it cannot learn, as it would not tell its own datagrams") {
  const FailingSocketCalls calls("getsockname");
  CHECK_THROWS_WITH_AS(UDPEncapsulation(calls, ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT), "no UDP socket port", std::runtime_error);
}

TEST_CASE("UDPEncapsulation loses the datagram its socket does not send, as a packet is lost on a cable, and does not stop the Alto that sent it") {
  const FailingSocketCalls calls("sendto");
  UDPEncapsulation         sending(calls, ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT);
  CHECK_NOTHROW(sending.send(EthernetPacketWords::packetOf({0001042})));
}

TEST_CASE("UDPEncapsulation tells its observer the address it could not send a packet to, once for each packet, so the host can write it") {
  const FailingSocketCalls calls("sendto");
  UDPEncapsulation         sending(calls, ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT);
  CableObserverSpy         observer;
  sending.registerObserver(&observer);
  CHECK_NOTHROW(sending.send(EthernetPacketWords::packetOf({0001042})));
  CHECK_NOTHROW(sending.send(EthernetPacketWords::packetOf({0001042})));
  CHECK(observer.unreached() == std::vector<std::string>{LOOPBACK, LOOPBACK});
}

TEST_CASE("UDPEncapsulation tells its observer nothing of a packet its socket sends") {
  UDPEncapsulation sending(ANY_FREE_PORT, LOOPBACK, LOOPBACK, DISCARD_PORT);
  CableObserverSpy observer;
  sending.registerObserver(&observer);
  sending.send(EthernetPacketWords::packetOf({0001042}));
  CHECK(observer.unreached().empty());
}
