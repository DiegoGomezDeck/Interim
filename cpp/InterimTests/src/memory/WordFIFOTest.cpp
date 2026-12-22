#include "doctest.h"

#include "memory/WordFIFO.hpp"
#include "snapshot/SnapshotCopy.hpp"
#include "snapshot/SnapshotEntries.hpp"


TEST_CASE("WordFIFO hands out the words loaded in the order they came") {
  const unsigned short first  = 0123;
  const unsigned short second = 0456;
  WordFIFO             fifo;
  CHECK(fifo.isEmpty());
  fifo.load(first);
  fifo.load(second);
  CHECK(!fifo.isEmpty());
  CHECK(fifo.take() == first);
  CHECK(fifo.take() == second);
  CHECK(fifo.isEmpty());
}

TEST_CASE("WordFIFO counts the words in it") {
  WordFIFO fifo;
  CHECK(fifo.count() == 0);
  fifo.load(0);
  fifo.load(0);
  CHECK(fifo.count() == 2);
  fifo.take();
  CHECK(fifo.count() == 1);
}

TEST_CASE("WordFIFO holds 16 words: a 17th word pushes the oldest out, as the display and Ethernet FIFOs do (ContrAlto 2)") {
  const int capacity = 16;
  WordFIFO  fifo;
  for (int word = 0; word <= capacity; word++) {
    fifo.load((unsigned short) word);
  }
  CHECK(fifo.count() == capacity);
  CHECK(fifo.take() == 1);
}

TEST_CASE("WordFIFO clear drops every word") {
  WordFIFO fifo;
  fifo.load(0);
  fifo.clear();
  CHECK(fifo.isEmpty());
}

TEST_CASE("WordFIFO shows its first word without taking it") {
  const unsigned short first = 0123;
  WordFIFO             fifo;
  fifo.load(first);
  fifo.load(0456);
  CHECK(fifo.first() == first);
  CHECK(fifo.count() == 2);
}

TEST_CASE("WordFIFO is full only with all its 16 words in it") {
  const int capacity = 16;
  WordFIFO  fifo;
  for (int word = 1; word < capacity; word++) {
    fifo.load(0);
  }
  CHECK(!fifo.isFull());
  fifo.load(0);
  CHECK(fifo.isFull());
}

TEST_CASE("WordFIFO taken from when empty gives the word in the cell its read pointer is at and moves the pointer on round the ring, as a 4-bit counter does, so it then holds the 15 words left in its other cells (Ethernet AFIFO PROM enet.a49, schematic 216323E sheet 10)") {
  const int capacity = 16;
  WordFIFO  fifo;
  for (int word = 0; word < capacity; word++) {
    fifo.load((unsigned short) (0100 + word));
  }
  for (int word = 0; word < capacity; word++) {
    fifo.take();
  }
  CHECK(fifo.take() == 0100);
  CHECK(fifo.count() == capacity - 1);
  CHECK(fifo.first() == 0101);
}

TEST_CASE("WordFIFO restored from a snapshot hands out the words of the one saved, in their order, wherever each ring starts") {
  const int capacity = 16;
  WordFIFO  saved;
  WordFIFO  restored;
  for (int word = 0; word < capacity + 3; word++) {
    saved.load((unsigned short) (0100 + word));
  }
  saved.take();
  restored.load(0);
  restored.take();
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.count() == capacity - 1);
  for (int word = 4; word < capacity + 3; word++) {
    CHECK(restored.take() == 0100 + word);
  }
  CHECK(restored.isEmpty());
}

TEST_CASE("WordFIFO restored from a snapshot has the words its emptied cells keep, which it hands out round its ring when taken from while empty, as the Ethernet FIFO's read counter does (Ethernet schematic 216323E sheet 10)") {
  const int capacity = 16;
  const int kept     = 3;
  WordFIFO  saved;
  WordFIFO  restored;
  for (int word = 0; word < capacity; word++) {
    saved.load((unsigned short) (0200 + word));
  }
  for (int word = 0; word < capacity - kept; word++) {
    saved.take();
  }
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.count() == kept);
  for (int word = 0; word < 2 * capacity; word++) {
    CHECK(restored.take() == saved.take());
    CHECK(restored.count() == saved.count());
  }
}

TEST_CASE("WordFIFO keeps its words when the snapshot lacks them") {
  WordFIFO fifo;
  fifo.load(1);
  fifo.load(2);
  fifo.load(3);
  fifo.take();
  SnapshotEntries::section().restore(&fifo);
  CHECK(fifo.count() == 2);
  CHECK(fifo.take() == 2);
  CHECK(fifo.take() == 3);
}
