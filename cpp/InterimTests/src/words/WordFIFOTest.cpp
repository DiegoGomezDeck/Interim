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
