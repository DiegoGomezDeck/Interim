#include "doctest.h"

#include "display/DisplayFIFO.hpp"
#include "snapshot/SnapshotCopy.hpp"


TEST_CASE("DisplayFIFO hands out the words DDR_ loaded in the order they came") {
  const unsigned short first  = 0123;
  const unsigned short second = 0456;
  DisplayFIFO          fifo;
  CHECK(fifo.isEmpty());
  fifo.load(first);
  fifo.load(second);
  CHECK(!fifo.isEmpty());
  CHECK(fifo.take() == first);
  CHECK(fifo.take() == second);
  CHECK(fifo.isEmpty());
}

TEST_CASE("DisplayFIFO stops DWT's wakeup at 12 words, as STOPWAKE in the DISPL.A38 PROM does") {
  const int   fullWords = 12;
  DisplayFIFO fifo;
  for (int word = 1; word < fullWords; word++) {
    fifo.load(0);
  }
  CHECK(!fifo.stopwake());
  fifo.load(0);
  CHECK(fifo.stopwake());
}

TEST_CASE("DisplayFIFO reads empty after a 16th unread word, as its write counter WA comes round to its read counter RA and DISPL.A38 gives MBEMPTY' at WA = RA; the 17th word goes into the RAM cell RA reads next (216339G sheet 8 a36, a37, a38) (unpatched ContrAlto 2 and Interim held 16 words, a 17th pushing the oldest out)") {
  const int   capacity = 16;
  DisplayFIFO fifo;
  for (int word = 0; word < capacity; word++) {
    fifo.load((unsigned short) word);
  }
  CHECK(fifo.isEmpty());
  CHECK(!fifo.stopwake());
  fifo.load((unsigned short) capacity);
  CHECK(fifo.take() == capacity);
  CHECK(fifo.isEmpty());
}

TEST_CASE("DisplayFIFO clear drops every word") {
  DisplayFIFO fifo;
  fifo.load(0);
  fifo.clear();
  CHECK(fifo.isEmpty());
}

TEST_CASE("DisplayFIFO restored from a snapshot hands out the words it held when saved") {
  const unsigned short first  = 0123;
  const unsigned short second = 0456;
  DisplayFIFO          saved;
  DisplayFIFO          restored;
  saved.load(first);
  saved.load(second);
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.take() == first);
  CHECK(restored.take() == second);
  CHECK(restored.isEmpty());
}

TEST_CASE("DisplayFIFO restored from a snapshot taken after a 16th unread word reads empty and then the word that comes next, as the one saved, since the RAM and its counters RA and WA are saved (216339G sheet 8 a36, a37, a38)") {
  const int   capacity = 16;
  DisplayFIFO saved;
  DisplayFIFO restored;
  for (int word = 0; word < capacity; word++) {
    saved.load((unsigned short) word);
  }
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.isEmpty());
  restored.load((unsigned short) capacity);
  CHECK(restored.take() == capacity);
  CHECK(restored.isEmpty());
}
