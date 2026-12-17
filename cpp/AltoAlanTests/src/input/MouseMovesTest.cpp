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

TEST_CASE("MouseMoves adds a move past its 64 slots to its last move, so a host that moves faster than the mouse hands out loses no motion: 64 moves of (+1,0) and then (+2,-3) end in (+3,-3)") {
  MouseMoves moves;
  for (int add = 0; add < MouseMoves::CAPACITY; add++) {
    moves.add(1, 0);
  }
  moves.add(2, -3);
  for (int remove = 1; remove < MouseMoves::CAPACITY; remove++) {
    CHECK(moves.firstDX() == 1);
    CHECK(moves.firstDY() == 0);
    moves.removeFirst();
  }
  CHECK(moves.firstDX() == 3);
  CHECK(moves.firstDY() == -3);
  moves.removeFirst();
  CHECK(moves.isEmpty());
}
