#include "doctest.h"

#include "input/MouseMoves.hpp"


TEST_CASE("MouseMoves is empty until a host adds a move") {
  MouseMoves moves;
  CHECK(moves.isEmpty());
  moves.add(3, 0);
  CHECK(!moves.isEmpty());
}

TEST_CASE("MouseMoves hands out its moves first in, first out, as ContrAlto 2's queue of MouseMovements: (+3,0) then (0,-2)") {
  MouseMoves moves;
  moves.add(3, 0);
  moves.add(0, -2);
  CHECK(moves.firstDX() == 3);
  CHECK(moves.firstDY() == 0);
  moves.removeFirst();
  CHECK(moves.firstDX() == 0);
  CHECK(moves.firstDY() == -2);
  moves.removeFirst();
  CHECK(moves.isEmpty());
}

TEST_CASE("MouseMoves keeps handing out moves first in, first out, long after its 64 slots have been used once") {
  const int  adds = 3 * MouseMoves::CAPACITY;
  MouseMoves moves;
  moves.add(0, 0);
  for (int add = 1; add <= adds; add++) {
    moves.add(add, -add);
    moves.removeFirst();
    CHECK(moves.firstDX() == add);
    CHECK(moves.firstDY() == -add);
  }
}
