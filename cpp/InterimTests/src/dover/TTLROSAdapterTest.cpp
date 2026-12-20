#include "doctest.h"

#include "dover/TTLROSAdapter.hpp"


static const unsigned short TWELVE_BITS = 07777;

TEST_CASE("TTLROSAdapter keeps BitClock (command 2) in bits 4-15 of status word 2 and MotorSpeed (command 3) in word 3, and echoes the last command in word 1: 3002 and 1707, a Dover at 350 bpi (Orbit guide 2.3, 2.4 and 3.1)") {
  const unsigned short setBitClock   = 025672;
  const unsigned short setMotorSpeed = 033253;
  TTLROSAdapter        adapter;
  adapter.command(setBitClock);
  adapter.command(setMotorSpeed);
  CHECK((adapter.statusWord(2) & TWELVE_BITS) == 3002);
  CHECK((adapter.statusWord(3) & TWELVE_BITS) == 1707);
  CHECK(adapter.statusWord(1) == setMotorSpeed);
}
