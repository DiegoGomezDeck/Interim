#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "fakes/CableObserverSpy.hpp"
#include "fakes/EthernetPacketWords.hpp"
#include "fakes/FailingSocketCalls.hpp"
#include "fakes/PacketReceiverSpy.hpp"
#include "fakes/PeerObserverSpy.hpp"
#include "network/PeerCable.hpp"

#include <arpa/inet.h>
#include <chrono>
#include <stdexcept>
#include <thread>
#include <vector>


static const char* const LOOPBACK          = "127.0.0.1";
static const int         ANY_FREE_PORT     = 0;
static const int         MAX_RECEIVE_WAITS = 100;
static const int         ARRIVAL_MILLIS    = 50;

class UnreachablePortSocketCalls : public SocketCalls {
private:
  const int _unreachablePort;

public:
  explicit UnreachablePortSocketCalls(int unreachablePort) :
    _unreachablePort(unreachablePort)
  {
  }

  ssize_t sendto(int socket, const void* bytes, size_t length, int flags, const sockaddr* destination, socklen_t destinationLength) const override {
    const sockaddr_in* endpoint = reinterpret_cast<const sockaddr_in*>(destination);
    return ntohs(endpoint->sin_port) == _unreachablePort ? -1 : SocketCalls::sendto(socket, bytes, length, flags, destination, destinationLength);
  }

};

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
  sending.send(EthernetPacketWords::packetOf(words));
  receiveFor(receiving, receiver, 1);
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == words);
}

TEST_CASE("PeerCable sends each packet to every peer it joined, as every station on a coaxial cable hears every packet") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  PeerCable                         sending(ANY_FREE_PORT);
  PeerCable                         first(ANY_FREE_PORT);
  PeerCable                         second(ANY_FREE_PORT);
  PacketReceiverSpy                 firstReceiver;
  PacketReceiverSpy                 secondReceiver;
  first.registerReceiver(&firstReceiver);
  second.registerReceiver(&secondReceiver);
  sending.joinPeer("first", LOOPBACK, first.localPort());
  sending.joinPeer("second", LOOPBACK, second.localPort());
  sending.send(EthernetPacketWords::packetOf(words));
  receiveFor(first, firstReceiver, 1);
  receiveFor(second, secondReceiver, 1);
  REQUIRE(firstReceiver.received().size() == 1);
  REQUIRE(secondReceiver.received().size() == 1);
  CHECK(firstReceiver.received()[0] == words);
  CHECK(secondReceiver.received()[0] == words);
}

TEST_CASE("PeerCable drops the packets that wait for it, as an Alto that stood still never heard them, and delivers those that come later") {
  const std::vector<unsigned short> old   = {0001042, 0000602, 0123456};
  const std::vector<unsigned short> fresh = {0001042, 0000602, 0000007};
  PeerCable                         sending(ANY_FREE_PORT);
  PeerCable                         receiving(ANY_FREE_PORT);
  PacketReceiverSpy                 receiver;
  receiving.registerReceiver(&receiver);
  sending.joinPeer("receiving", LOOPBACK, receiving.localPort());
  sending.send(EthernetPacketWords::packetOf(old));
  sending.send(EthernetPacketWords::packetOf(old));
  std::this_thread::sleep_for(std::chrono::milliseconds(ARRIVAL_MILLIS));
  receiving.dropPending();
  sending.send(EthernetPacketWords::packetOf(fresh));
  receiveFor(receiving, receiver, 1);
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == fresh);
}

TEST_CASE("PeerCable no longer sends to a peer that left, as Bonjour tells when a device's Interim is gone, and still sends to the others") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  PeerCable                         sending(ANY_FREE_PORT);
  PeerCable                         staying(ANY_FREE_PORT);
  PeerCable                         leaving(ANY_FREE_PORT);
  PacketReceiverSpy                 stayingReceiver;
  PacketReceiverSpy                 leavingReceiver;
  staying.registerReceiver(&stayingReceiver);
  leaving.registerReceiver(&leavingReceiver);
  sending.joinPeer("staying", LOOPBACK, staying.localPort());
  sending.joinPeer("leaving", LOOPBACK, leaving.localPort());
  sending.leavePeer("leaving");
  sending.send(EthernetPacketWords::packetOf(words));
  receiveFor(staying, stayingReceiver, 1);
  receiveFor(leaving, leavingReceiver, 1);
  CHECK(stayingReceiver.received().size() == 1);
  CHECK(leavingReceiver.received().empty());
}

TEST_CASE("PeerCable sends to the endpoint a peer joined with last, as Bonjour resolves a device's Interim again when it changes address or port") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  PeerCable                         sending(ANY_FREE_PORT);
  PeerCable                         before(ANY_FREE_PORT);
  PeerCable                         after(ANY_FREE_PORT);
  PacketReceiverSpy                 beforeReceiver;
  PacketReceiverSpy                 afterReceiver;
  before.registerReceiver(&beforeReceiver);
  after.registerReceiver(&afterReceiver);
  sending.joinPeer("moving", LOOPBACK, before.localPort());
  sending.joinPeer("moving", LOOPBACK, after.localPort());
  sending.send(EthernetPacketWords::packetOf(words));
  receiveFor(after, afterReceiver, 1);
  receiveFor(before, beforeReceiver, 1);
  CHECK(afterReceiver.received().size() == 1);
  CHECK(beforeReceiver.received().empty());
}

TEST_CASE("PeerCable never joins the service it advertises itself, which Bonjour also finds, so the Alto never hears its own packets, and still sends to the others") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  PeerCable                         self(ANY_FREE_PORT);
  PeerCable                         other(ANY_FREE_PORT);
  PacketReceiverSpy                 selfReceiver;
  PacketReceiverSpy                 otherReceiver;
  self.registerReceiver(&selfReceiver);
  other.registerReceiver(&otherReceiver);
  self.nameItself("self");
  self.joinPeer("self", LOOPBACK, self.localPort());
  self.joinPeer("other", LOOPBACK, other.localPort());
  self.send(EthernetPacketWords::packetOf(words));
  receiveFor(other, otherReceiver, 1);
  receiveFor(self, selfReceiver, 1);
  CHECK(otherReceiver.received().size() == 1);
  CHECK(selfReceiver.received().empty());
}

TEST_CASE("PeerCable lets go of the peer it joined before it learned that the peer's name is its own, as Bonjour may find the service before it confirms its name") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  PeerCable                         self(ANY_FREE_PORT);
  PeerCable                         other(ANY_FREE_PORT);
  PacketReceiverSpy                 selfReceiver;
  PacketReceiverSpy                 otherReceiver;
  self.registerReceiver(&selfReceiver);
  other.registerReceiver(&otherReceiver);
  self.joinPeer("self", LOOPBACK, self.localPort());
  self.joinPeer("other", LOOPBACK, other.localPort());
  self.nameItself("self");
  self.send(EthernetPacketWords::packetOf(words));
  receiveFor(other, otherReceiver, 1);
  receiveFor(self, selfReceiver, 1);
  CHECK(otherReceiver.received().size() == 1);
  CHECK(selfReceiver.received().empty());
}

TEST_CASE("PeerCable needs no broadcast from its socket, which an iPhone or an iPad does not give without the multicast entitlement") {
  const FailingSocketCalls calls("setsockopt");
  const PeerCable          cable(calls, ANY_FREE_PORT);
  CHECK(cable.localPort() > 0);
}

TEST_CASE("PeerCable still sends a packet to the other peers when sending to one peer fails") {
  const std::vector<unsigned short> words = {0001042, 0000602};
  PeerCable                         failing(ANY_FREE_PORT);
  PeerCable                         other(ANY_FREE_PORT);
  const UnreachablePortSocketCalls  calls(failing.localPort());
  PeerCable                         sending(calls, ANY_FREE_PORT);
  PacketReceiverSpy                 otherReceiver;
  other.registerReceiver(&otherReceiver);
  sending.joinPeer("a failing peer", LOOPBACK, failing.localPort());
  sending.joinPeer("b other peer", LOOPBACK, other.localPort());
  CHECK_NOTHROW(sending.send(EthernetPacketWords::packetOf(words)));
  receiveFor(other, otherReceiver, 1);
  REQUIRE(otherReceiver.received().size() == 1);
  CHECK(otherReceiver.received()[0] == words);
}

TEST_CASE("PeerCable tells its observer each peer it could not send a packet to, so the host can log it") {
  PeerCable                        failing(ANY_FREE_PORT);
  PeerCable                        other(ANY_FREE_PORT);
  const UnreachablePortSocketCalls calls(failing.localPort());
  PeerCable                        sending(calls, ANY_FREE_PORT);
  CableObserverSpy                 observer;
  sending.registerObserver(&observer);
  sending.joinPeer("failing", LOOPBACK, failing.localPort());
  sending.joinPeer("other", LOOPBACK, other.localPort());
  sending.send(EthernetPacketWords::packetOf({0001042, 0000602}));
  CHECK(observer.unreached() == std::vector<std::string>{"failing"});
}

TEST_CASE("PeerCable refuses a socket it cannot make non-blocking, as receivePending would then stop the frame loop") {
  const FailingSocketCalls calls("fcntl F_SETFL");
  CHECK_THROWS_WITH_AS(PeerCable(calls, ANY_FREE_PORT), "no non-blocking UDP socket", std::runtime_error);
}

TEST_CASE("PeerCable refuses a socket whose bound port it cannot learn, as Bonjour advertises that port to the peers") {
  const FailingSocketCalls calls("getsockname");
  CHECK_THROWS_WITH_AS(PeerCable(calls, ANY_FREE_PORT), "no UDP socket port", std::runtime_error);
}

TEST_CASE("PeerCable tells its peer observer who joins and who leaves, once each, and never itself") {
  PeerCable       cable(ANY_FREE_PORT);
  PeerObserverSpy observer;
  cable.registerPeerObserver(&observer);
  cable.nameItself("own");
  cable.joinPeer("own", LOOPBACK, 1);
  cable.joinPeer("iPad", "192.168.1.20", 1);
  cable.joinPeer("iPad", "192.168.1.20", 1);
  cable.leavePeer("iPad");
  cable.leavePeer("iPad");
  CHECK(observer.joined() == std::vector<std::string>{"iPad at 192.168.1.20"});
  CHECK(observer.left() == std::vector<std::string>{"iPad at 192.168.1.20"});
}
