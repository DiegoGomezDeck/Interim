#include "doctest.h"

#include "ethernet/EthernetPacket.hpp"
#include "snapshot/SnapshotCopy.hpp"


TEST_CASE("EthernetPacket starts empty") {
  const EthernetPacket packet;
  CHECK(packet.length() == 0);
}

TEST_CASE("EthernetPacket keeps the words appended to it in order, the first holding the destination and source hosts (manual 7.1)") {
  const unsigned short destinationAndSource = 0001042;
  const unsigned short pupType              = 0000602;
  EthernetPacket       packet;
  packet.append(destinationAndSource);
  packet.append(pupType);
  CHECK(packet.length() == 2);
  CHECK(packet.word(0) == destinationAndSource);
  CHECK(packet.word(1) == pupType);
}

TEST_CASE("EthernetPacket clear empties it") {
  EthernetPacket packet;
  packet.append(0123);
  packet.clear();
  CHECK(packet.length() == 0);
}

TEST_CASE("EthernetPacket holds up to 4096 words, as ContrAlto 2's output buffer, and drops the words past them") {
  const int      maxWords = 4096;
  EthernetPacket packet;
  for (int word = 0; word <= maxWords; word++) {
    packet.append((unsigned short) word);
  }
  CHECK(packet.length() == maxWords);
  CHECK(packet.word(maxWords - 1) == maxWords - 1);
}

TEST_CASE("EthernetPacket copyFrom makes it hold the same words as another packet") {
  EthernetPacket original;
  EthernetPacket copy;
  original.append(0111);
  original.append(0222);
  copy.append(0333);
  copy.copyFrom(original);
  CHECK(copy.length() == 2);
  CHECK(copy.word(0) == 0111);
  CHECK(copy.word(1) == 0222);
}

TEST_CASE("EthernetPacket removeLast takes its last word off, and leaves an empty packet empty") {
  EthernetPacket packet;
  packet.removeLast();
  CHECK(packet.length() == 0);
  packet.append(0111);
  packet.append(0222);
  packet.removeLast();
  CHECK(packet.length() == 1);
  CHECK(packet.word(0) == 0111);
}

TEST_CASE("EthernetPacket restored from a snapshot holds the words it was saved with, and no more") {
  EthernetPacket saved;
  EthernetPacket restored;
  saved.append(0001042);
  saved.append(0123456);
  restored.append(0);
  restored.append(0);
  restored.append(0);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.length() == 2);
  CHECK(restored.word(0) == 0001042);
  CHECK(restored.word(1) == 0123456);
}
