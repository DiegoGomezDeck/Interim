#include "doctest.h"

#include "input/XBUS.hpp"


static const int XBUS_ADDRESS = 0177020;

TEST_CASE("XBUS answers to its four addresses, 177020B to 177023B (MADR.A65 IOSEL 7; AltoDefs.d \"Alto II only\")") {
  CHECK_FALSE(XBUS::isXBUS(XBUS_ADDRESS - 1));
  CHECK(XBUS::isXBUS(XBUS_ADDRESS));
  CHECK(XBUS::isXBUS(XBUS_ADDRESS + 3));
  CHECK_FALSE(XBUS::isXBUS(XBUS_ADDRESS + 4));
}

TEST_CASE("XBUS reads all ones with nothing on J2: the mux's D7 inputs X(0-15) have no pull-up, and open TTL inputs read 1 (217173G sh.15-16), where ContrAlto 2 reads 0") {
  const XBUS xbus;
  CHECK(xbus.read() == 0177777);
}
