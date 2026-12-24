#include "DaisyWheel.hpp"


int DaisyWheel::petalOf(int character) {
  return (character < FIRST ? 'w' : character) - FIRST;
}

bool DaisyWheel::hasInk(int character, int row, int column) {
  return ((DaisyWheelGlyphs::ROWS[petalOf(character)][row] >> (WIDTH - 1 - column)) & 1) != 0;
}
