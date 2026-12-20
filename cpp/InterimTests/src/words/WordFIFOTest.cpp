#include "doctest.h"

#include "words/WordFIFO.hpp"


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

TEST_CASE("WordFIFO gives its words by their place from the oldest, also after the ring wraps") {
  const int capacity = 16;
  WordFIFO  fifo;
  for (int word = 0; word < capacity + 3; word++) {
    fifo.load((unsigned short) word);
  }
  CHECK(fifo.word(0) == 3);
  CHECK(fifo.word(capacity - 1) == capacity + 2);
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
