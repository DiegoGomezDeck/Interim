#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "ethernet/EthernetPacketQueue.hpp"


static const int MAX_QUEUED_PACKETS = 32;

static EthernetPacket packetOf(unsigned short first, unsigned short second) {
  EthernetPacket packet;
  packet.append(first);
  packet.append(second);
  return packet;
}

TEST_CASE("EthernetPacketQueue starts empty") {
  const EthernetPacketQueue queue;
  CHECK(queue.isEmpty());
}

TEST_CASE("EthernetPacketQueue gives the packets received first in, first out, as ContrAlto 2's queue of next packets") {
  EthernetPacketQueue queue;
  EthernetPacket      dequeued;
  queue.enqueue(packetOf(0111, 0112));
  queue.enqueue(packetOf(0221, 0222));
  CHECK_FALSE(queue.isEmpty());
  queue.dequeue(&dequeued);
  CHECK(dequeued.length() == 2);
  CHECK(dequeued.word(0) == 0111);
  CHECK(dequeued.word(1) == 0112);
  queue.dequeue(&dequeued);
  CHECK(dequeued.word(0) == 0221);
  CHECK(queue.isEmpty());
}

TEST_CASE("EthernetPacketQueue holds 32 packets: one more drops the oldest (ContrAlto 2's maximum of queued packets)") {
  EthernetPacketQueue queue;
  EthernetPacket      dequeued;
  for (int packet = 0; packet <= MAX_QUEUED_PACKETS; packet++) {
    queue.enqueue(packetOf((unsigned short) packet, 0));
  }
  for (int packet = 1; packet <= MAX_QUEUED_PACKETS; packet++) {
    REQUIRE_FALSE(queue.isEmpty());
    queue.dequeue(&dequeued);
    CHECK(dequeued.word(0) == packet);
  }
  CHECK(queue.isEmpty());
}

TEST_CASE("EthernetPacketQueue clear drops every packet") {
  EthernetPacketQueue queue;
  queue.enqueue(packetOf(0111, 0112));
  queue.clear();
  CHECK(queue.isEmpty());
}
