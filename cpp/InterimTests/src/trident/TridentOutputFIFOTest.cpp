#include "doctest.h"

#include "snapshot/SnapshotCopy.hpp"
#include "trident/TridentOutputFIFO.hpp"
#include "words/Word16.hpp"


TEST_CASE("TridentOutputFIFO hands out the tag and data words loaded in the order they came, each with its tag bit, the FIFO's 17th bit (TriConBody.mu KTAG_ 'WRITES A TAG INSTRUCTION', KDTA_ 'WRITES A DATA WORD')") {
  TridentOutputFIFO fifo;
  CHECK(fifo.isEmpty());
  fifo.loadTag(077400);
  fifo.loadData(0123);
  CHECK(fifo.count() == 2);
  CHECK(fifo.isTag());
  CHECK(fifo.take() == 077400);
  CHECK_FALSE(fifo.isTag());
  CHECK(fifo.take() == 0123);
  CHECK(fifo.isEmpty());
}

TEST_CASE("TridentOutputFIFO holds 16 words and drops a 17th, as ContrAlto 2's output FIFO does") {
  const int         capacity = 16;
  TridentOutputFIFO fifo;
  for (int word = 0; word < capacity; word++) {
    fifo.loadData(Word16::fromInt(word));
  }
  fifo.loadTag(0177777);
  CHECK(fifo.count() == capacity);
  CHECK(fifo.take() == 0);
  CHECK_FALSE(fifo.isTag());
}

TEST_CASE("TridentOutputFIFO is empty once cleared") {
  TridentOutputFIFO fifo;
  fifo.loadTag(1);
  fifo.clear();
  CHECK(fifo.isEmpty());
}

TEST_CASE("TridentOutputFIFO restored from a snapshot hands out the tag and data words it held when saved, each with its tag bit") {
  TridentOutputFIFO saved;
  TridentOutputFIFO restored;
  saved.loadTag(077400);
  saved.loadData(0123);
  saved.loadTag(050144);
  saved.take();
  SnapshotCopy::copy(saved, &restored);
  CHECK(restored.count() == 2);
  CHECK_FALSE(restored.isTag());
  CHECK(restored.take() == 0123);
  CHECK(restored.isTag());
  CHECK(restored.take() == 050144);
  CHECK(restored.isEmpty());
}
