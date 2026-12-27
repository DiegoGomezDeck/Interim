#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "fakes/EthernetCableSpy.hpp"
#include "fakes/EthernetPacketWords.hpp"
#include "fakes/FailingSocketCalls.hpp"
#include "fakes/OutputStreamSpy.hpp"
#include "fakes/PacketReceiverSpy.hpp"
#include "network/PacketTrace.hpp"
#include "network/UDPEncapsulation.hpp"

#include <sstream>
#include <vector>


TEST_CASE("PacketTrace sends a packet on the cable it traces and writes a line of it: destination and source host, type, in octal as the manual writes them, and its words") {
  std::ostringstream lines;
  EthernetCableSpy   cable;
  PacketTrace        trace(&cable, lines);
  trace.send(EthernetPacketWords::packetOf({0000042, 0001000, 0123456}));
  REQUIRE(cable.sent().size() == 1);
  CHECK(cable.sent()[0] == std::vector<unsigned short>{0000042, 0001000, 0123456});
  CHECK(lines.str() == "sent to 0 from 42, type 1000, 3 words\n");
}

TEST_CASE("PacketTrace hands its receiver the packets the cable delivers and writes a line of each") {
  std::ostringstream lines;
  EthernetCableSpy   cable;
  PacketTrace        trace(&cable, lines);
  PacketReceiverSpy  receiver;
  trace.registerReceiver(&receiver);
  cable.deliver({0021143, 0000602});
  REQUIRE(receiver.received().size() == 1);
  CHECK(receiver.received()[0] == std::vector<unsigned short>{0021143, 0000602});
  CHECK(lines.str() == "received to 42 from 143, type 602, 2 words\n");
}

TEST_CASE("PacketTrace has the cable deliver the packets waiting on it when asked to") {
  std::ostringstream lines;
  EthernetCableSpy   cable;
  PacketTrace        trace(&cable, lines);
  trace.receivePending();
  CHECK(cable.receivePendingCalls() == 1);
}

TEST_CASE("PacketTrace has the cable drop the packets waiting on it when asked to, and writes no line of them") {
  std::ostringstream lines;
  EthernetCableSpy   cable;
  PacketTrace        trace(&cable, lines);
  trace.dropPending();
  CHECK(cable.dropPendingCalls() == 1);
  CHECK(cable.receivePendingCalls() == 0);
  CHECK(lines.str().empty());
}

TEST_CASE("PacketTrace writes a packet too short for a type with the words it has") {
  std::ostringstream lines;
  EthernetCableSpy   cable;
  PacketTrace        trace(&cable, lines);
  trace.send(EthernetPacketWords::packetOf({0000042}));
  CHECK(lines.str() == "sent to 0 from 42, 1 word\n");
}

TEST_CASE("PacketTrace flushes each line, so it shows through a pipe while the Alto runs") {
  OutputStreamSpy  lines;
  EthernetCableSpy cable;
  PacketTrace      trace(&cable, lines);
  trace.send(EthernetPacketWords::packetOf({0000042, 0001000}));
  cable.deliver({0021143, 0000602});
  CHECK(lines.flushes() == 2);
}

TEST_CASE("PacketTrace of the UDP cable writes after the line of a packet that the cable lost it, with the address it could not send it to, and flushes that line too") {
  const FailingSocketCalls calls("sendto");
  UDPEncapsulation         udp(calls, 0, "127.0.0.1", "127.0.0.1", 9);
  OutputStreamSpy          lines;
  PacketTrace              trace(&udp, lines);
  trace.send(EthernetPacketWords::packetOf({0000042, 0001000, 0123456}));
  CHECK(lines.str() == "sent to 0 from 42, type 1000, 3 words\nlost: could not send it to 127.0.0.1\n");
  CHECK(lines.flushes() == 2);
}
