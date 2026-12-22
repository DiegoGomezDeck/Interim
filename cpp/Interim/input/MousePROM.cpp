#include "MousePROM.hpp"


int MousePROM::lineAt(int address, int a) {
  return (address >> a) & 1;
}

int MousePROM::phaseAt(int address, int firstA) {
  const int line1 = lineAt(address, firstA);
  const int line2 = lineAt(address, firstA + 2);
  return line2 == 0 ? line1 : 3 - line1;
}

int MousePROM::linesOf(int phase, int firstA) {
  const int line1 = phase == 1 || phase == 2 ? 1 : 0;
  const int line2 = phase >= 2 ? 1 : 0;
  return (line1 << firstA) | (line2 << (firstA + 2));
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

int MousePROM::codeOf(int move, int minus, int plus) {
  if (move < 0) {
    return minus;
  }
  return move > 0 ? plus : 0;
}

int MousePROM::read(int address) {
  return codeOf(moveAt(address, X_A_LINES), X_MINUS, X_PLUS) + codeOf(moveAt(address, Y_A_LINES), Y_MINUS, Y_PLUS);
}
