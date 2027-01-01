#include "DaisyWheel.hpp"

#include <algorithm>
#include <cstdlib>


int DaisyWheel::glyphOf(int character) {
  return (character < FIRST ? 'w' : character) - FIRST;
}

int DaisyWheel::petalOf(int character) {
  return PETALS[glyphOf(character)];
}

int DaisyWheel::petalsBetween(int from, int to) {
  const int petals = std::abs(to - from);
  return std::min(petals, DaisyWheelGlyphs::COUNT - petals);
}

bool DaisyWheel::hasInk(int character, int row, int column) {
  return ((DaisyWheelGlyphs::ROWS[glyphOf(character)][row] >> (WIDTH - 1 - column)) & 1) != 0;
}
