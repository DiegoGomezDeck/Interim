#include "AltoBoards.hpp"


AltoBoards AltoBoards::none() {
  return AltoBoards(false, false);
}

AltoBoards AltoBoards::withTrident() {
  return AltoBoards(true, false);
}

AltoBoards AltoBoards::withOrbit() {
  return AltoBoards(false, true);
}

AltoBoards AltoBoards::withTridentAndOrbit() {
  return AltoBoards(true, true);
}

AltoBoards::AltoBoards(bool trident, bool orbit) :
  _trident(trident),
  _orbit(orbit)
{
}

bool AltoBoards::hasTrident() const {
  return _trident;
}

bool AltoBoards::hasOrbit() const {
  return _orbit;
}
