#include "doctest.h"

#include "display/DisplayFIFO.hpp"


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

TEST_CASE("DisplayFIFO raises FIFOFULL at 15 words, as ContrAlto 2 does, one word before its 16 words are taken") {
  const int   fullWords = 15;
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
