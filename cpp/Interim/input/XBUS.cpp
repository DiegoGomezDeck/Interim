#include "XBUS.hpp"


XBUS::XBUS()
{
}

bool XBUS::isXBUS(int address) {
  return address >= ADDRESS && address < ADDRESS + WORDS;
}

unsigned short XBUS::read() const {
  return OPEN;
}
