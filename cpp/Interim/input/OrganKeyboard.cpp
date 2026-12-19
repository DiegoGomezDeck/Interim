#include "OrganKeyboard.hpp"


OrganKeyboard::OrganKeyboard()
{
}

bool OrganKeyboard::isOrganKeyboard(int address) {
  return address >= ADDRESS && address < ADDRESS + WORDS;
}

unsigned short OrganKeyboard::read() const {
  return IDLE;
}
