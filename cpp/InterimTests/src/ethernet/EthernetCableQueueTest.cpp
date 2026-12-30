#include "doctest.h"

#include "ethernet/EthernetCableEvent.hpp"
#include "ethernet/EthernetCableQueue.hpp"

#include <stdexcept>


static const unsigned short NO_WORD = 0;

TEST_CASE("EthernetCableQueue gives back the events of a cable in the order they were added, each once its cycle has come") {
  EthernetCableQueue queue;
  queue.add(5, EthernetCableEvent::SIGNAL_STARTED, NO_WORD);
  queue.add(39, EthernetCableEvent::PACKET_WORD, 0123);
  CHECK(queue.nextCycle() == 5);
  CHECK_FALSE(queue.isDueAt(4));
  REQUIRE(queue.isDueAt(5));
  CHECK(queue.nextEvent() == EthernetCableEvent::SIGNAL_STARTED);
  queue.removeNext();
  CHECK_FALSE(queue.isDueAt(38));
  REQUIRE(queue.isDueAt(40));
  CHECK(queue.nextEvent() == EthernetCableEvent::PACKET_WORD);
  CHECK(queue.nextWord() == 0123);
  queue.removeNext();
  CHECK(queue.isEmpty());
}

TEST_CASE("EthernetCableQueue with no event has none due and never a next one") {
  const EthernetCableQueue queue;
  CHECK(queue.isEmpty());
  CHECK_FALSE(queue.isDueAt(1000000));
  CHECK((queue.nextCycle() == EthernetCableQueue::NEVER));
}

TEST_CASE("EthernetCableQueue forgets the events after a cycle and keeps the ones up to it") {
  EthernetCableQueue queue;
  queue.add(5, EthernetCableEvent::PACKET_WORD, 1);
  queue.add(6, EthernetCableEvent::PACKET_WORD, 2);
  queue.add(7, EthernetCableEvent::PACKET_WORD, 3);
  queue.forgetAfter(5);
  CHECK(queue.nextWord() == 1);
  queue.removeNext();
  CHECK(queue.isEmpty());
}

TEST_CASE("EthernetCableQueue refuses an event it has no room for, rather than lose the first one") {
  EthernetCableQueue queue;
  for (int event = 0; event < EthernetCableQueue::CAPACITY; event++) {
    queue.add(event, EthernetCableEvent::PACKET_WORD, NO_WORD);
  }
  CHECK_THROWS_AS(queue.add(EthernetCableQueue::CAPACITY, EthernetCableEvent::PACKET_WORD, NO_WORD), std::logic_error);
}
