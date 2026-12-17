#include "doctest.h"

#include "cpu/IdleMouse.hpp"


TEST_CASE("IdleMouse reads MOUSE 0, no motion, on every read, as a mouse that is not moved (ContrAlto 2's idle mouse)") {
  const int noMotion = 0;
  IdleMouse mouse;
  CHECK(mouse.readMouse() == noMotion);
  CHECK(mouse.readMouse() == noMotion);
}
