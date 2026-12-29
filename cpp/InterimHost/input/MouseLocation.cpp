#include "MouseLocation.hpp"

#include "words/Word16.hpp"


static const bool NOT_EXTENDED = false;

MouseLocation::MouseLocation(const MainMemory* mainMemory) :
  _mainMemory(mainMemory)
{
}

int MouseLocation::x() const {
  return Word16::toSigned(_mainMemory->read(MOUSEX, Task::MRT, NOT_EXTENDED));
}

int MouseLocation::y() const {
  return Word16::toSigned(_mainMemory->read(MOUSEY, Task::MRT, NOT_EXTENDED));
}
