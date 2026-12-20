#include "doctest.h"

#include "fakes/IOAreaFake.hpp"
#include "input/MouseLocation.hpp"
#include "memory/XMMainMemory.hpp"


static const int MOUSEX = 0424;
static const int MOUSEY = 0425;

TEST_CASE("MouseLocation reads where the MRT microcode keeps the mouse, MOUSEX and MOUSEY (424B, 425B), in two's complement: (605, 177776B) is (605, -2)") {
  const unsigned short x = 605;
  const unsigned short y = 0177776;
  IOAreaFake           ioArea;
  XMMainMemory         mainMemory(&ioArea);
  const MouseLocation  location(&mainMemory);
  mainMemory.write(MOUSEX, x);
  mainMemory.write(MOUSEY, y);
  CHECK(location.x() == 605);
  CHECK(location.y() == -2);
}
