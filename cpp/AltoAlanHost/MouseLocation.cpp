#include "MouseLocation.hpp"


static const bool NOT_EXTENDED = false;

MouseLocation::MouseLocation(const MainMemory* mainMemory) :
  _mainMemory(mainMemory)
{
}

int MouseLocation::x() const {
  return (short) _mainMemory->read(MOUSEX, Task::MRT, NOT_EXTENDED);
}

int MouseLocation::y() const {
  return (short) _mainMemory->read(MOUSEY, Task::MRT, NOT_EXTENDED);
}
