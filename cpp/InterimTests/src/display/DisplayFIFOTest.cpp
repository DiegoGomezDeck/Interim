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
  CHECK(!fifo.isFull());
  fifo.load(0);
  CHECK(fifo.isFull());
}

TEST_CASE("DisplayFIFO holds 16 words: a 17th word pushes the oldest out (ContrAlto 2)") {
  const int   capacity = 16;
  DisplayFIFO fifo;
  for (int word = 0; word <= capacity; word++) {
    fifo.load((unsigned short) word);
  }
  CHECK(fifo.take() == 1);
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
