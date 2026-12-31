#include "doctest.h"

#include "hardwaresound/AltoVoice.hpp"

#include <cmath>


TEST_CASE("AltoVoice of the first Alto is the one measured: its own seeds, its turn from the start and the exact pace") {
  const AltoVoice first(0);
  CHECK(first.seedFrom(1000) == 1000);
  CHECK(first.firstTurn() == 0);
  CHECK(first.pace() == 1);
}

TEST_CASE("AltoVoice gives each Alto of a room other seeds, another point of the turn and a pace of its own, within half a hundredth") {
  for (int alto = 1; alto < 8; alto++) {
    for (int other = 0; other < alto; other++) {
      CHECK(AltoVoice(alto).seedFrom(1) != AltoVoice(other).seedFrom(1));
      CHECK(std::abs(AltoVoice(alto).firstTurn() - AltoVoice(other).firstTurn()) > 0.01);
      CHECK(std::abs(AltoVoice(alto).pace() - AltoVoice(other).pace()) > 0.0001);
    }
    CHECK(std::abs(AltoVoice(alto).pace() - 1) <= 0.005);
  }
}
