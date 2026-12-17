#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/UDPEncapsulationFrame.hpp"

#include <vector>


static EthernetPacket packetOf(const std::vector<unsigned short>& words) {
  EthernetPacket packet;
  for (unsigned short word : words) {
    packet.append(word);
  }
  return packet;
}

static std::vector<int> bytesOf(const UDPEncapsulationFrame& frame) {
  std::vector<int> bytes;
  for (int index = 0; index < frame.length(); index++) {
    bytes.push_back(frame.byteAt(index));
  }
  return bytes;
}

static UDPEncapsulationFrame frameOf(const std::vector<int>& bytes) {
  UDPEncapsulationFrame frame;
  for (int byte : bytes) {
    frame.appendByte(byte);
  }
  return frame;
}

static std::vector<unsigned short> wordsOf(const EthernetPacket& packet) {
  std::vector<unsigned short> words;
  for (int index = 0; index < packet.length(); index++) {
    words.push_back(packet.word(index));
  }
  return words;
}

TEST_CASE("UDPEncapsulationFrame encodes a packet as ContrAlto 2's UDPEncapsulation sends it: its length in words, then its words, each most significant byte first") {
  const std::vector<int> bytes = {0x00, 0x02, 0x02, 0x22, 0x01, 0x82};
  UDPEncapsulationFrame  frame;
  frame.encode(packetOf({0001042, 0000602}));
  CHECK(bytesOf(frame) == bytes);
}

TEST_CASE("UDPEncapsulationFrame decodes the packet a ContrAlto 2 datagram carries") {
  const std::vector<unsigned short> words = {0001042, 0000602, 0177777};
  UDPEncapsulationFrame             sent;
  EthernetPacket                    received;
  sent.encode(packetOf(words));
  const UDPEncapsulationFrame datagram = frameOf(bytesOf(sent));
  REQUIRE(datagram.holdsPacket());
  datagram.decodeInto(&received);
  CHECK(wordsOf(received) == words);
}

TEST_CASE("UDPEncapsulationFrame holds no packet in a datagram under two words, which ContrAlto 2 drops") {
  CHECK_FALSE(frameOf({}).holdsPacket());
  CHECK_FALSE(frameOf({0x00, 0x01, 0x22}).holdsPacket());
  CHECK(frameOf({0x00, 0x01, 0x22, 0x01}).holdsPacket());
}

TEST_CASE("UDPEncapsulationFrame holds no packet in a datagram shorter than its length word says, an invalid 3 Mbit packet length header for ContrAlto 2") {
  CHECK_FALSE(frameOf({0x00, 0x02, 0x02, 0x22, 0x01}).holdsPacket());
}

TEST_CASE("UDPEncapsulationFrame decodes only the words its length word counts, ignoring bytes past them") {
  const std::vector<unsigned short> words = {0001042};
  EthernetPacket                    received;
  frameOf({0x00, 0x01, 0x02, 0x22, 0x01, 0x82}).decodeInto(&received);
  CHECK(wordsOf(received) == words);
}

TEST_CASE("UDPEncapsulationFrame encoding a packet replaces the bytes it held") {
  const std::vector<int> bytes = {0x00, 0x01, 0x02, 0x22};
  UDPEncapsulationFrame  frame;
  frame.encode(packetOf({0001042, 0000602}));
  frame.encode(packetOf({0001042}));
  CHECK(bytesOf(frame) == bytes);
}

TEST_CASE("UDPEncapsulationFrame travels on ContrAlto 2's UDP port, 42424") {
  const int contrAltoPort = 42424;
  const int port          = UDPEncapsulationFrame::CONTRALTO_PORT;
  CHECK(port == contrAltoPort);
}
