#include "doctest.h"

#include "words/RingIndex.hpp"



TEST_CASE("RingIndex is empty until a slot is added, and full when all its slots are taken") {
  const int capacity = 3;
  RingIndex ring(capacity);
  CHECK(ring.isEmpty());
  CHECK_FALSE(ring.isFull());
  ring.addSlot();
  CHECK_FALSE(ring.isEmpty());
  CHECK_FALSE(ring.isFull());
  ring.addSlot();
  ring.addSlot();
  CHECK(ring.isFull());
}

TEST_CASE("RingIndex adds the slots one after another, and hands them out first in, first out") {
  const int capacity = 4;
  RingIndex ring(capacity);
  CHECK(ring.addSlot() == 0);
  CHECK(ring.addSlot() == 1);
  CHECK(ring.lastSlot()  == 1);
  CHECK(ring.firstSlot() == 0);
  ring.removeFirst();
  CHECK(ring.firstSlot() == 1);
  ring.removeFirst();
  CHECK(ring.isEmpty());
}

TEST_CASE("RingIndex wraps its slots around its capacity: with 3 slots, the fourth added slot is slot 0 again once the first is removed") {
  const int capacity = 3;
  RingIndex ring(capacity);
  ring.addSlot();
  ring.addSlot();
  ring.addSlot();
  ring.removeFirst();
  CHECK(ring.addSlot()   == 0);
  CHECK(ring.lastSlot()  == 0);
  CHECK(ring.firstSlot() == 1);
  ring.removeFirst();
  ring.removeFirst();
  CHECK(ring.firstSlot() == 0);
}

TEST_CASE("RingIndex drops its last slot, and adds that one again") {
  const int capacity = 3;
  RingIndex ring(capacity);
  ring.addSlot();
  ring.addSlot();
  ring.removeLast();
  CHECK(ring.count()    == 1);
  CHECK(ring.lastSlot() == 0);
  CHECK(ring.addSlot()  == 1);
}

TEST_CASE("RingIndex counts its slots taken and gives the slot of each, first in at 0, wrapped around the ring") {
  const int capacity = 3;
  RingIndex ring(capacity);
  ring.addSlot();
  ring.addSlot();
  ring.removeFirst();
  ring.addSlot();
  ring.addSlot();
  CHECK(ring.count() == 3);
  CHECK(ring.slot(0) == 1);
  CHECK(ring.slot(1) == 2);
  CHECK(ring.slot(2) == 0);
}

TEST_CASE("RingIndex cleared has no slot taken, and adds the next one at slot 0") {
  const int capacity = 3;
  RingIndex ring(capacity);
  ring.addSlot();
  ring.addSlot();
  ring.removeFirst();
  ring.clear();
  CHECK(ring.isEmpty());
  CHECK(ring.count() == 0);
  CHECK(ring.addSlot() == 0);
}
