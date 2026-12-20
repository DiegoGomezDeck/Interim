#include "MousePROM.hpp"


const int MousePROM::CODES[MOVES * MOVES] = { 4, 3, 5, 1, 0, 2, 7, 6, 8 };

int MousePROM::lineAt(int address, int a) {
  return (address >> a) & 1;
}

int MousePROM::phaseAt(int address, int firstA) {
  const int line1 = lineAt(address, firstA);
  const int line2 = lineAt(address, firstA + 2);
  return line2 == 0 ? line1 : 3 - line1;
}

int MousePROM::moveAt(int address, int firstA) {
  const int current  = phaseAt(address, firstA);
  const int previous = phaseAt(address, firstA + 1);
  const int edges    = (current - previous + PHASES) % PHASES;
  if (edges == 1) {
    return -1;
  }
  return edges == PHASES - 1 ? 1 : 0;
}

int MousePROM::read(int address) {
  return CODES[(moveAt(address, X_A_LINES) + 1) * MOVES + moveAt(address, Y_A_LINES) + 1];
}
