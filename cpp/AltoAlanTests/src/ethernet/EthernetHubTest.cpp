#include "doctest.h"

#include "cpu/PriorityEncoder.hpp"
#include "ethernet/EthernetController.hpp"
#include "ethernet/EthernetHub.hpp"
#include "ethernet/EthernetHubPort.hpp"
#include "ethernet/EthernetPacket.hpp"
#include "fakes/PacketReceiverSpy.hpp"
#include "timing/Scheduler.hpp"

#include <memory>
#include <stdexcept>
#include <vector>


static EthernetPacket packetOf(const std::vector<unsigned short>& words) {
  EthernetPacket packet;
  for (unsigned short word : words) {
    packet.append(word);
  }
  return packet;
}

TEST_CASE("EthernetHub carries a packet sent through one port to the receiver of every other port, as the Ether carries it to every station (manual 7.0)") {
  const std::vector<unsigned short> words= {0000042, 0000602};
  EthernetHub                       hub;
  EthernetHubPort                   sender(&hub);
  EthernetHubPort                   first(&hub);
  EthernetHubPort                   second(&hub);
  PacketReceiverSpy                 firstReceiver;
  PacketReceiverSpy                 secondReceiver;
  hub.plug(&sender);
  hub.plug(&first);
  hub.plug(&second);
  first.registerReceiver(&firstReceiver);
  second.registerReceiver(&secondReceiver);
  sender.send(packetOf(words));
  REQUIRE(firstReceiver.received().size() == 1);
  REQUIRE(secondReceiver.received().size() == 1);
  CHECK(firstReceiver.received()[0] == words);
  CHECK(secondReceiver.received()[0] == words);
}

TEST_CASE("EthernetHub does not carry a packet back to the port that sent it: a transmitting Alto does not receive its own packet, as ContrAlto 2 drops the UDP datagrams it sent") {
  EthernetHub       hub;
  EthernetHubPort   sender(&hub);
  EthernetHubPort   other(&hub);
  PacketReceiverSpy senderReceiver;
  hub.plug(&sender);
  hub.plug(&other);
  sender.registerReceiver(&senderReceiver);
  sender.send(packetOf({0000042}));
  CHECK(senderReceiver.received().empty());
}

TEST_CASE("EthernetHubPort with no receiver registered drops the packets the hub carries to it") {
  EthernetHub     hub;
  EthernetHubPort sender(&hub);
  EthernetHubPort other(&hub);
  hub.plug(&sender);
  hub.plug(&other);
  sender.send(packetOf({0000042}));
}

TEST_CASE("EthernetHub takes up to 256 ports, the stations an Ethernet connects (manual 7.0)") {
  const int                                     maxPorts = 256;
  EthernetHub                                   hub;
  std::vector<std::unique_ptr<EthernetHubPort>> ports;
  for (int port = 0; port <= maxPorts; port++) {
    ports.push_back(std::make_unique<EthernetHubPort>(&hub));
  }
  for (int port = 0; port < maxPorts; port++) {
    hub.plug(ports[(size_t) port].get());
  }
  CHECK_THROWS_AS(hub.plug(ports.back().get()), std::logic_error);
}

TEST_CASE("EthernetHub carries a packet one EthernetController sends into the input FIFO of another's started receiver, followed by the checksum word (ContrAlto 2)") {
  const std::vector<unsigned short> words              = {0000042, 0000602, 0123456};
  const unsigned short              checksumWord       = 0177777;
  const int                         hostAddress        = 042;
  const int                         transmissionCycles = 513;
  const int                         receptionCycles    = 1000;
  EthernetHub                       hub;
  EthernetHubPort                   senderPort(&hub);
  EthernetHubPort                   receiverPort(&hub);
  Scheduler                         senderScheduler;
  Scheduler                         receiverScheduler;
  PriorityEncoder                   senderWakeups;
  PriorityEncoder                   receiverWakeups;
  EthernetController                sender(&senderScheduler, &senderWakeups, hostAddress);
  EthernetController                receiver(&receiverScheduler, &receiverWakeups, hostAddress);
  hub.plug(&senderPort);
  hub.plug(&receiverPort);
  sender.reset();
  receiver.reset();
  sender.connectHostInterface(&senderPort);
  receiver.connectHostInterface(&receiverPort);
  receiver.startInput();
  sender.startOutput();
  for (unsigned short word : words) {
    sender.writeOutputFIFO(word);
  }
  sender.endTransmission();
  for (int cycle = 0; cycle < transmissionCycles; cycle++) {
    senderScheduler.cycle();
  }
  for (int cycle = 0; cycle < receptionCycles; cycle++) {
    receiverScheduler.cycle();
  }
  for (unsigned short word : words) {
    CHECK(receiver.readInputFIFO() == word);
  }
  CHECK(receiver.readInputFIFO() == checksumWord);
  CHECK(receiver.operationDone());
}
